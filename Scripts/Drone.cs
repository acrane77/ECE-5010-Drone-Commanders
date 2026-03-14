using Godot;
using System;
using System.Collections.Generic;
using Wasmtime;

public enum DroneState { Idle, Mining, Moving }

public partial class Drone : MoveableBody
{
    public Planet planet;
    public Minimap minimap;
    private bool move = false;

    // --- State & Selection Data ---
    public bool IsSelected = false;
    public DroneState CurrentState = DroneState.Idle;
    public Node2D CurrentTarget = null;
    
    // --- Scan/Mining Upgrades Data ---
    public float ScanRadius = 500.0f;
    public float MineRange = 100.0f;
    public List<Node2D> LastScanResults = new List<Node2D>();

    // --- Wasmtime Engines ---
    private Wasmtime.Engine _wasmEngine;
    private Module _wasmModule;
    private Store _wasmStore;
    private Linker _wasmLinker;
    private Instance _wasmInstance;
    private Memory _wasmMemory;
    private bool _isScriptLoaded = false;
    
    public override void _Ready()
    {
        base._Ready();
        AddToGroup("drones");
        
        minimap = GetTree().GetFirstNodeInGroup("minimap_camera") as Minimap;
        if (minimap != null) minimap = minimap.Add_Body(this, true) as Minimap;

        InputPickable = true;

        InitializeWasm();
    }

    private void InitializeWasm()
    {
        try {
            _wasmEngine = new Wasmtime.Engine();
            // IMPORTANT: Replace with the actual path to your compiled .wasm file
            _wasmModule = Module.FromFile(_wasmEngine, "res://wasm/c_interpreter.wasm");
            _wasmStore = new Store(_wasmEngine);
            _wasmLinker = new Linker(_wasmEngine);

            // Bind our C# methods using the Binder
            var binder = new DroneScriptBinder(this);
            binder.BindDroneMethods(_wasmLinker, _wasmStore);

            // Instantiate!
            _wasmInstance = _wasmLinker.Instantiate(_wasmStore, _wasmModule);
            _wasmMemory = _wasmInstance.GetMemory("memory");
        } 
        catch (Exception e) {
            GD.PrintErr($"[{Name}] Failed to initialize Wasmtime: {e.Message}");
        }
    }
    
    public void Deselect() 
    {
        IsSelected = false;
    }

    public void ReceiveScriptBroadcast(string code)
    {
        if (!IsSelected) return; // Ignore if we aren't the selected drone!

        var allocString = _wasmInstance.GetFunction<int, int>("allocString");
        var loadScript = _wasmInstance.GetFunction<int, int>("load");
        var getError = _wasmInstance.GetFunction<int>("getError");

        if (allocString == null || loadScript == null) return;

        // Using Wasmtime 34.0.2 clean string passing!
        int byteLength = System.Text.Encoding.UTF8.GetByteCount(code);
        int ptr = allocString(byteLength + 1);
        
        _wasmMemory.WriteString(ptr, code + "\0"); 
        
        int success = loadScript(ptr);

        if (success == 0) {
            int errorPtr = getError();
            string errorMessage = _wasmMemory.ReadNullTerminatedString(errorPtr);
            GD.PrintErr($"[{Name}] Script Load Error: {errorMessage}");
            _isScriptLoaded = false;
        } else {
            GD.Print($"[{Name}] Script loaded successfully!");
            _isScriptLoaded = true;
        }
    }

    public void StartMining(Node2D target)
    {
        CurrentTarget = target;
        CurrentState = DroneState.Mining;
    }
    
    public override void _PhysicsProcess(double delta)
    {
        base._PhysicsProcess(delta);
        
        // 1. WASM TICK LOOP
        if (_isScriptLoaded) 
        {
            var tickScript = _wasmInstance.GetFunction<float, int>("tick");
            if (tickScript != null) {
                int success = tickScript((float)delta);
                if (success == 0) {
                    var getError = _wasmInstance.GetFunction<int>("getError");
                    string errorMessage = _wasmMemory.ReadNullTerminatedString(getError());
                    GD.PrintErr($"[{Name}] Runtime Error: {errorMessage}");
                    _isScriptLoaded = false; // Stop executing on crash
                }
            }
        }

        if (CurrentState == DroneState.Mining && CurrentTarget != null) 
        {
            if (GlobalPosition.DistanceTo(CurrentTarget.GlobalPosition) <= MineRange) {
                // Assuming Asteroids have a TakeDamage method or similar:
                // if (CurrentTarget is Asteroid ast) ast.TakeDamage(10 * (float)delta);
                GD.Print($"[{Name}] Mining {CurrentTarget.Name}...");
            } else {
                CurrentState = DroneState.Idle;
                CurrentTarget = null;
                GD.Print($"[{Name}] Mining target out of range. Idling.");
            }
        }

        Vector2 velocity = Velocity;
        if (velocity.Length() > 200.0f) velocity = velocity.Normalized() * 200.0f;
        if (!move) velocity = Vector2.Zero;
        
        Velocity = MaxVelocity(velocity);
        MoveAndSlide();
    }
    
    public override void _InputEvent(Viewport viewport, InputEvent @event, int shapeIdx) {
        if (@event is InputEventMouseButton mouseEvent) {
            if (mouseEvent.ButtonIndex == MouseButton.Left && mouseEvent.Pressed) {
                
                // Deselect all others, select this one
                GetTree().CallGroup("drones", "Deselect");
                IsSelected = true;
                
                GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.DroneClicked);
            }
        }
    }

    protected override void Die()
    {
        if (minimap != null) minimap.Delete_Body(this);
        _wasmEngine?.Dispose();
        _wasmStore?.Dispose();
        QueueFree();
    }
}