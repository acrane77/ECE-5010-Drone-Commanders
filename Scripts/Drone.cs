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
	
	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	public delegate int MineDelegate(int targetId);

	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	public delegate int ScanDelegate(int targetType, float radius);

	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	public delegate void PrintDelegate(string message);

	[DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
	public static extern void init_callbacks(MineDelegate mine, ScanDelegate scan, PrintDelegate print);

	[DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
	public static extern bool load(string sourceString);

	[DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
	public static extern bool tick(float delta);

	[DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
	public static extern IntPtr getError();

	// Keep references to delegates so C# doesnt delete them
	private MineDelegate _mineCallback;
	private ScanDelegate _scanCallback;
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
		_scanCallback = HostScan;
		_printCallback = HostPrint;

		init_callbacks(_mineCallback, _scanCallback, _printCallback);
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
				GD.Print($"[{Name}] Mining {CurrentTarget.Name}...");
			} else {
				CurrentState = DroneState.Idle;
				CurrentTarget = null;
				GD.Print($"[{Name}] Mining target out of range. Idling.");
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
		MineTarget(targetId);
		return 1; 
	}

	private int HostScan(int targetType, float radius) 
	{
		return Scan(targetType, radius);
	}

	private void HostPrint(string message)
	{
		GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.PrintToTerminal, message);
	}

	public int Scan(int targetType, float radius)
	{	
		// TODO: add droneScan functionality
		LastScanResults.Clear();
		string groupName = targetType == 1 ? "asteroids" : "enemies";
		var nodes = GetTree().GetNodesInGroup(groupName);
		
		foreach (Node node in nodes)
		{
			if (node is Node2D node2d)
			{
				float distance = GlobalPosition.DistanceTo(node2d.GlobalPosition);
				if (distance <= radius)
				{
					LastScanResults.Add(node2d);
				}
			}
		}

		GD.Print($"[{Name}] SCAN: Found {LastScanResults.Count} objects of type {targetType}.");
		return LastScanResults.Count;
	}

	public void MineTarget(int index)
	{
		if (index >= 0 && index < LastScanResults.Count)
		{
			Node2D target = LastScanResults[index];
			GD.Print($"[{Name}] MINE: Accepted command to mine {target.Name}!");
			
			// TODO: Define droneMine or implement here
			// droneMine(target); 
			CurrentState = DroneState.Mining;
			CurrentTarget = target;
		}
		else
		{
			GD.PrintErr($"[{Name}] MINE: Invalid target index {index}.");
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
	
	public void OpenDroneInventory()
	{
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
