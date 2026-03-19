using Godot;
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Reflection;

public enum DroneState { Idle, Mining, Moving }

public partial class Drone : MoveableBody
{
	public Asteroid asteroid;
	public Planet planet;
	public Minimap minimap;
	private bool move = false;

	public bool IsSelected = false;
	public DroneState CurrentState = DroneState.Idle;
	public Node2D CurrentTarget = null;
	
	public float ScanRadius = 500.0f;
	public float MineRange = 100.0f;
	public List<Node2D> LastScanResults = new List<Node2D>();
	
	[Export]
	public Inventory inventory_template;
	public Inventory inventory;
	
	private bool _isScriptLoaded = false;
	
	public int drone_id;
	public string script_code;
	
	private float _mine_timer = 0.0f;
	private float _mine_speed = 2.0f;
	
	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	public delegate int MineDelegate(int targetId);

	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	public delegate int ScanCountDelegate(float radius);

	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	public delegate void ScanFillDelegate(IntPtr buffer);

	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	public delegate void PrintDelegate(string message);

	[DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
	public static extern void init_callbacks(MineDelegate mine, ScanCountDelegate scanC, ScanFillDelegate scanF, PrintDelegate print);

	[DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
	public static extern bool load(string sourceString);

	[DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
	public static extern bool tick(float delta);

	[DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
	public static extern IntPtr getError();

	[StructLayout(LayoutKind.Sequential)]
	public struct FfiScanResults
	{
		public int id;
		public int type;
		public float distance;
	}

	// Keep references to delegates so C# doesnt delete them
	private MineDelegate _mineCallback;
	private ScanCountDelegate _scanCountCallback;
	private ScanFillDelegate _scanFillCallback;
	private PrintDelegate _printCallback;
	
	// This static constructor runs once the moment the Drone script loads in the game
	static Drone()
	{
		NativeLibrary.SetDllImportResolver(Assembly.GetExecutingAssembly(), ResolveLibrary);
	}

	private static IntPtr ResolveLibrary(string libraryName, Assembly assembly, DllImportSearchPath? searchPath)
	{
		if (libraryName == "c_interpreter")
		{
			// Determine the correct file extension for whoever is running the game
			string fileName = "c_interpreter.so"; 
			if (OperatingSystem.IsWindows()) fileName = "c_interpreter.dll";
			else if (OperatingSystem.IsMacOS()) fileName = "c_interpreter.dylib";

			// convert "res://" into a dynamic absolute path
			string absolutePath = ProjectSettings.GlobalizePath($"res://{fileName}");

			if (NativeLibrary.TryLoad(absolutePath, out IntPtr handle))
			{
				return handle;
			}
		}
		
		return IntPtr.Zero;
	}
	
	private void ExecuteHarvest() {
		if (!IsInstanceValid(CurrentTarget)) return;

		// 1. Try to get the master script from Metadata
		Node targetScript = null;
		if (CurrentTarget.HasMeta("master_script")) {
			targetScript = CurrentTarget.GetMeta("master_script").As<Node>();
		} 
		// 2. Fallback: Check if the target itself has the script
		else if (CurrentTarget.HasMethod("GetRandomDrop")) {
			targetScript = CurrentTarget;
		}

		if (targetScript != null && targetScript.HasMethod("GetRandomDrop")) {
			GD.Print("SUCCESS: Found GetRandomDrop via Metadata");
			
			InventoryItem item = (InventoryItem)targetScript.Call("GetRandomDrop");
			if (item != null) {
				sendItemToInventory(item);
				HostPrint($"[{Name}] SUCCESS: Mined {item.name}!");
				OpenDroneInventory(); 
			}
		} else {
			// This print will tell us exactly what the drone is looking at
			GD.PrintErr($"FAIL: Target {CurrentTarget.Name} has no master_script meta and no Method.");
		}
	}
	
	public override void _Ready()
	{
		base._Ready();
		
		// Duplicate inventory resourcerather than using the .tres file itself 
		// since there can be multiple drones.
		if (inventory_template != null) {
			inventory = inventory_template.clone();
		}
		
		AddToGroup("drones");
		
		Scanner.AreaEntered += OnAreaEntered;
		Scanner.AreaExited += OnAreaExited;
		
		minimap = GetTree().GetFirstNodeInGroup("minimap_camera") as Minimap;
		if (minimap != null) minimap = minimap.Add_Body(this, true) as Minimap;

		InputPickable = true;

		// Initialize Native C++ Callbacks
		_mineCallback = HostMine;
		_scanFillCallback = HostScanFill;
		_scanCountCallback = HostScanCount;
		_printCallback = HostPrint;

		init_callbacks(_mineCallback, _scanCountCallback, _scanFillCallback, _printCallback);
	}

	protected override void OnAreaEntered(Area2D area) 
	{
		if (area.IsInGroup("planet") || area.IsInGroup("asteroid")) scanned.Add(area);
	}
	
	protected override void OnAreaExited(Area2D area) 
	{
		if (area.IsInGroup("planet") || area.IsInGroup("asteroid")) scanned.Remove(area);
	}
	
	protected override void Die() 
	{
		if (minimap != null) minimap.Delete_Body(this);
		QueueFree();
	}

	public void ReceiveScriptBroadcast(string code)
	{
		if (!IsSelected) return; 

		// Load the script natively
		bool success = load(code);
		
		if (!success) {
			// read the C++ error string from memory
			string error = Marshal.PtrToStringAnsi(getError());
			GD.PrintErr($"[{Name}] C++ Load Error: {error}");
			_isScriptLoaded = false;
		} else {
			_isScriptLoaded = true;
		}
	}

	public void ReceiveStopBroadcast()
	{
		if (!IsSelected) return;

		if (_isScriptLoaded)
		{
			_isScriptLoaded = false; 
			
			// Reset the drone's physical state
			CurrentState = DroneState.Idle;
			CurrentTarget = null;
			move = false;
			Velocity = Vector2.Zero;

			HostPrint($"\nC:\\DroneOS\\System32> [{Name}] Script Terminated by User \n");
		}
	}

	public override void _PhysicsProcess(double delta)
	{
		// Tick the native C++ script
		if (_isScriptLoaded) 
		{
			bool success = tick((float)delta);
			if (!success) {
				string error = Marshal.PtrToStringAnsi(getError());
				GD.PrintErr($"[{Name}] C++ Runtime Error: {error}");
				_isScriptLoaded = false; 
			}
		}

		if (CurrentState == DroneState.Mining && CurrentTarget != null) 
		{
			if (GlobalPosition.DistanceTo(CurrentTarget.GlobalPosition) <= MineRange) {
				_mine_timer += (float)delta;
				
				if (Engine.GetFramesDrawn() % 30 == 0) {
					HostPrint($"[{Name}] Mining {CurrentTarget.Name}... {(_mine_timer / _mine_speed) * 100:0}%");
				}
				if (_mine_timer >= _mine_speed) {
					_mine_timer = 0.0f;
					ExecuteHarvest();
				}
			} 
			else {
				CurrentState = DroneState.Idle;
				CurrentTarget = null;
			}
		}

		Vector2 velocity = Velocity;
		float Delta = (float)delta;
		
		if (velocity.Length() > 200.0f) velocity = velocity.Normalized() * 200.0f;
		if (!move) velocity = Vector2.Zero;
		
		Velocity = MaxVelocity(velocity);
		MoveAndSlide();
	}

	private int HostMine(int targetId) 
	{
		return MineTarget(targetId);
	}

	public unsafe void HostScanFill(IntPtr bufferPtr) 
	{
		FfiScanResults* buffer = (FfiScanResults*)bufferPtr;

		for (int i = 0; i < LastScanResults.Count; i++)
		{
			var node = LastScanResults[i];

			buffer[i].id = unchecked((int)node.GetInstanceId());
			buffer[i].distance = GlobalPosition.DistanceTo(node.GlobalPosition);

			if (node.IsInGroup("asteroids")) buffer[i].type = 1;
			else if (node.IsInGroup("enemies")) buffer[i].type = 2;
			else if (node.IsInGroup("planets")) buffer[i].type = 3;
			else if (node.IsInGroup("drones")) buffer[i].type = 4;
			else if (node.IsInGroup("player")) buffer[i].type = 5;
			else buffer[i].type = 0;
		}
	}

	public int HostScanCount(float radius)
	{
		return Scan(radius);
	}

	private void HostPrint(string message)
	{
		GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.PrintToTerminal, message);
	}

	public int Scan(float radius)
	{	
		
		LastScanResults.Clear();

		string[] groups = { "asteroids", "enemies", "planets", "drones", "player" };
		
		foreach (string group in groups)
		{
			var nodes = GetTree().GetNodesInGroup(group);
			foreach (Node node in nodes)
			{
				if (node == this) continue;

				if (node is Node2D node2d)
				{
					float distance = GlobalPosition.DistanceTo(node2d.GlobalPosition);
					if (distance <= radius)
					{
						LastScanResults.Add(node2d);
					}
				}
			}
		}

		return LastScanResults.Count;
	}

	

	public int MineTarget(int index)
	{
		if (index >= 0 && index < LastScanResults.Count)
		{
			Node2D target = LastScanResults[index];
			GD.Print($"[{Name}] MINE: Accepted command to mine {target.Name}!");
			
			// TODO: Define droneMine or implement here
			// droneMine(target); 
			CurrentState = DroneState.Mining;
			CurrentTarget = target;
			return 1;
		}
		else
		{
			GD.PrintErr($"[{Name}] MINE: Invalid target index {index}.");
			return 0;
		}
	}

	public override void _InputEvent(Viewport viewport, InputEvent @event, int shapeIdx) 
	{
		if (@event is InputEventMouseButton mouseEvent) {
			if (mouseEvent.ButtonIndex == MouseButton.Left && mouseEvent.Pressed) {
				GetTree().CallGroup("drones", "Deselect");
				IsSelected = true;
				GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.DroneClicked);
				GlobalEvents.Instance.selected_drone = this;
				OpenDroneInventory();
			}
		}
	}
	
	public void Deselect() 
	{
		IsSelected = false;
	}
	
	public override void _ExitTree()
	{
		base._ExitTree();
	}
	
	public void sendItemToInventory(InventoryItem inv_item) {
		inventory.insert(inv_item);
	}
	
	public void OpenDroneInventory() {
		InventoryUI drone_inv_ui = GetTree().Root.FindChild("DroneInventoryUI", true, false) as InventoryUI;
		Label drone_inv_label = drone_inv_ui.GetNode<Label>("CenterContainer/VBoxContainer/Label");
		CanvasLayer drone_hud_layer = GetTree().Root.FindChild("DroneHUDCanvasLayer", true, false) as CanvasLayer;
		Label drone_options_label = drone_hud_layer.GetNode<Label>(
			"DroneHUD/DroneOptionsContainer/DroneOptionsElements/Label");
		
		if (drone_inv_ui != null) {
			drone_inv_ui.setInventory(this.inventory);
			drone_inv_label.Text = $"Drone {drone_id} Inventory";
			drone_options_label.Text = $"Drone {drone_id} Options";
		}
	}
}
