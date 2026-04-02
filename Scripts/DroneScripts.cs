// This file is for defining Drone scripts only
// For other drone implementations go to Drone.cs

using Godot;
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Reflection;
using System.Runtime.CompilerServices;

public partial class Drone
{
    // State
    public List<Node2D> LastScanResults = new List<Node2D>();
    public float ScanRadius = 500.0f;
    public string script_code;
    private bool _isScriptLoaded = false;
    private Vector2 _velocity = Vector2.Zero;
    private Vector2 _moveTarget = Vector2.Zero;
    private bool _hasTarget = false;

    private Vector2 _missileTarget = Vector2.Zero;
    private bool _hasMissileTarget = false;
    private int _cannonTarget = -1;
    private bool _hasCannonTarget = false;

    // Delegates
    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate int MineDelegate(int targetId);

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate int ScanCountDelegate(float radius);

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate void ScanFillDelegate(IntPtr buffer);

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate void PrintDelegate(string message);

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate void MoveDelegate(float x, float y);

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate void StopDelegate();

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate int IsMovingDelegate();

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate int CargoCountDelegate();

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate void CargoFillDelegate(IntPtr buffer);

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate int GetCargoAmountDelegate(int index);

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate int FireCannonDelegate(int targetIndex);

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate int FireMissileDelegate(float x, float y);

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate void GetPowerDelegate(IntPtr buffer);

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate void FollowDelegate(int index);

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate int IsFollowingDelegate();

    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    public delegate int DropCargoDelegate(int index, int amount);

    // DllImports 
    [DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
    public static extern void init_callbacks(
        int id,
        MineDelegate mine, ScanCountDelegate scanC, ScanFillDelegate scanF, 
        PrintDelegate print, MoveDelegate move, StopDelegate stop, 
        IsMovingDelegate is_moving, CargoCountDelegate cargoC, CargoFillDelegate cargoF,
        GetCargoAmountDelegate getCargoAmount, FireCannonDelegate fireCannon, FireMissileDelegate fireMissile,
        GetPowerDelegate getPower, FollowDelegate follow, IsFollowingDelegate is_following,
        DropCargoDelegate dropCargo
    );

    [DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern bool load(int id, string sourceString);

    [DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
    public static extern bool tick(int id, float delta);

    [DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr getError(int id);

    [DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
    public static extern void sync_drone_state(int id, float x, float y, float dx, float dy, int health, int battery, int cargo, int max_cargo);

    [DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
    public static extern void execute_main(int id);

    [DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
    public static extern void destroy(int id);

    // FFI structs 
    [StructLayout(LayoutKind.Sequential)]
    public struct FfiScanResults
    {
        public int id;
        public int type;
        public float distance;
        public float x;
        public float y;
    }

    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Ansi)]
    public struct FfiCargoSlot 
    {
        public int amount;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 64)]
        public string name;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct FfiPowerState
    {
        public float battery;
        public float draw;
    }

    // Delegate fields 
    private MineDelegate _mineCallback;
    private ScanCountDelegate _scanCountCallback;
    private ScanFillDelegate _scanFillCallback;
    private PrintDelegate _printCallback;
    private MoveDelegate _moveCallback;
    private StopDelegate _stopCallback;
    private IsMovingDelegate _isMovingCallback;
    private CargoCountDelegate _cargoCountCallback;
    private CargoFillDelegate _cargoFillCallback;
    private GetCargoAmountDelegate _getCargoAmountCallback;
    private FireCannonDelegate  _fireCannonCallback;
    private FireMissileDelegate _fireMissileCallback;
    private GetPowerDelegate _getPowerCallback;
    private FollowDelegate _followCallback;
    private IsFollowingDelegate _isFollowingCallback;
    private DropCargoDelegate _dropCargoCallback;

    // Library resolver
    static Drone()
    {
        NativeLibrary.SetDllImportResolver(Assembly.GetExecutingAssembly(), ResolveLibrary);
    }

    private static IntPtr ResolveLibrary(string libraryName, Assembly assembly, DllImportSearchPath? searchPath)
    {
        if (libraryName == "c_interpreter")
        {
            string fileName = "c_interpreter.so";
            if (OperatingSystem.IsWindows()) fileName = "c_interpreter.dll";
            else if (OperatingSystem.IsMacOS()) fileName = "c_interpreter.dylib";

            string absolutePath = ProjectSettings.GlobalizePath($"res://{fileName}");
            if (NativeLibrary.TryLoad(absolutePath, out IntPtr handle))
                return handle;
        }
        return IntPtr.Zero;
    }

    // Initialize scripts
    private void InitScripts()
    {
        _mineCallback = HostMine;
        _scanCountCallback = HostScanCount;
        _scanFillCallback = HostScanFill;
        _printCallback = HostPrint;
        _moveCallback = HostMove;
        _stopCallback = HostStop;
        _isMovingCallback = HostIsMoving;
        _cargoCountCallback = HostCargoCount;
        _cargoFillCallback = HostCargoFill;
        _getCargoAmountCallback = HostGetCargoAmount;
        _fireCannonCallback  = HostFireCannon;
        _fireMissileCallback = HostFireMissile;
        _getPowerCallback = HostGetPower;
        _followCallback = HostFollow;
        _isFollowingCallback = HostIsFollowing;
        _dropCargoCallback = HostDropCargo;

        init_callbacks(
            drone_id,
            _mineCallback, _scanCountCallback, _scanFillCallback,
            _printCallback, _moveCallback, _stopCallback,
            _isMovingCallback, _cargoCountCallback, _cargoFillCallback,
            _getCargoAmountCallback, _fireCannonCallback, _fireMissileCallback,
            _getPowerCallback, _followCallback, _isFollowingCallback,
            _dropCargoCallback
        );
    }

    // Tick the scripts
    private void TickScripts(float delta)
    {
        if (!_isScriptLoaded) return;

        sync_drone_state(
            drone_id,
            GlobalPosition.X, GlobalPosition.Y,
            Velocity.X, Velocity.Y,
            health,
            (int)_battery,
            0, // cargo placeholder
            100 // max_cargo placeholder
        );

        bool success = tick(drone_id, delta);
        if (!success) {
            string error = Marshal.PtrToStringAnsi(getError(drone_id));
            GD.PrintErr($"[{Name}] C++ Runtime Error: {error}");
            _isScriptLoaded = false;
        }
    }

    // Public scripting API
    public void ReceiveScriptBroadcast(string code)
    {
        if (!IsSelected) return;

        bool success = load(drone_id, code);

        if (!success) {
            string error = Marshal.PtrToStringAnsi(getError(drone_id));
            GD.PrintErr($"[{Name}] C++ Load Error: {error}");
            _isScriptLoaded = false;
        } else {
            // Sync drone state before executing main so drone properties dont default before move() is called.
            sync_drone_state(drone_id, GlobalPosition.X, GlobalPosition.Y, Velocity.X, Velocity.Y, health, (int)_battery, 0, 100);
            execute_main(drone_id);

            _isScriptLoaded = true;
        }
    }

    public void ReceiveStopBroadcast()
    {
        if (!IsSelected) return;

        if (_isScriptLoaded) {
            _isScriptLoaded = false;
            CurrentState = DroneState.Idle;
            CurrentTarget = null;
            move = false;
            _follow_target = null;
            Velocity = Vector2.Zero;

            destroy(drone_id); // This frees the interpreter, does not destroy drone obj.
            HostPrint($"\nC:\\DroneOS\\System32> [{Name}] Script Terminated by User \n");
        }
    }

    // Host callbacks 
    private void HostMove(float x, float y)
    {
        _moveTarget = new Vector2(x, y);
        _hasTarget = true;
        move = true;
    }

    private void HostStop()
    {
        _follow_target = null;
        _hasTarget = false;
        move = false;
        _hasCannonTarget = false;
        _hasMissileTarget = false;
        Velocity = Vector2.Zero;
    }

    private void HostPrint(string message)
    {
        GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.PrintToTerminal, message);
    }

    public int HostScanCount(float radius) 
    {
        if (_low_power)
        {
            HostPrint("scan: unavailable in low power mode.\n");
            return 0;
        }
        return Scan(radius);
    }

    public unsafe void HostScanFill(IntPtr bufferPtr)
    {
        FfiScanResults* buffer = (FfiScanResults*)bufferPtr;

        for (int i = 0; i < LastScanResults.Count; i++) {
            var node = LastScanResults[i];

            buffer[i].id = unchecked((int)node.GetInstanceId());
            buffer[i].distance = GlobalPosition.DistanceTo(node.GlobalPosition);
            buffer[i].x = node.GlobalPosition.X;
            buffer[i].y = node.GlobalPosition.Y;

            if (node.IsInGroup("asteroids")) buffer[i].type = 1;
            else if (node.IsInGroup("enemies")) buffer[i].type = 2;
            else if (node.IsInGroup("planets")) buffer[i].type = 3;
            else if (node.IsInGroup("drones")) buffer[i].type = 4;
            else if (node.IsInGroup("player")) buffer[i].type = 5;
            else if (node.IsInGroup("station")) buffer[i].type = 6;
            else if (node.IsInGroup("sun")) buffer[i].type = 7;
            else buffer[i].type = 0;
        }
    }

    private int HostMine(int targetId) 
    {
        if (_low_power)
        {
            HostPrint("mine: unavailable in low power mode.\n");
            return 0;
        }
        return MineTarget(targetId);
    }

    private int HostIsMoving() 
    {
        return _hasTarget ? 1 : 0;
    }

    private int HostCargoCount() 
    {
        if (_low_power)
        {
            HostPrint("cargo: unavailable in low power mode.\n");
            return 0;
        }

        if (inventory == null) return 0;
        int count = 0;
        
        foreach (var slot in inventory.slots)
        {
            if (slot != null && slot.item != null) count ++;
        }
        return count;
    }


    public void HostCargoFill(IntPtr bufferPtr)
    {
        if (inventory == null) return;
        
        int stride = Marshal.SizeOf<FfiCargoSlot>();
        int i = 0;

        foreach (var slot in inventory.slots) 
        {
            if (slot == null || slot.item == null) continue;

            FfiCargoSlot ffiSlot = new FfiCargoSlot {
                amount = slot.amount,
                name = slot.item.name ?? ""
            };

            Marshal.StructureToPtr(ffiSlot, bufferPtr + (i * stride), false);
            i++;
        }
    }

    private int HostGetCargoAmount(int index)
    {
        if (_low_power)
        {
            HostPrint("get_cargo: unavailable in low power mode.\n");
            return 0;
        }

        if (inventory == null) return -1;
        int i = 0;
        
        foreach (var slot in inventory.slots) 
        {
            if (slot == null || slot.item == null) continue;
            if (i == index) return slot.amount;
            i++;
        }
        return -1;
    }

    private int HostFireCannon(int targetIndex)
    {   
        if (_low_power)
        {
            HostPrint("fire_cannon: unavailable in low power mode.\n");
            return 0;
        }

        if (_battery < CANNON_DRAIN)
        {
            HostPrint($"[Drone {drone_id}] fire_cannon: insufficient battery\n");
            return 0;
        }

        if (_hasCannonTarget || _hasMissileTarget) return 0; // already rotating
        if (!Attack_Timer.IsStopped()) return 0;

        if (targetIndex < 0 || targetIndex >= LastScanResults.Count) {
            HostPrint($"fire_cannon: invalid target index {targetIndex}\n");
            return 0;
        }

        _battery -= CANNON_DRAIN;
        CalculatePowerDraw(CANNON_DRAIN);
        _cannonTarget = targetIndex;
        _hasCannonTarget = true;
        return 1;
    }

    private int HostFireMissile(float x, float y)
    {
        if (_low_power)
        {
            HostPrint("fire_missile: unavailable in low power mode.\n");
            return 0;
        }
        if (_battery < MISSILE_DRAIN)
        {
            HostPrint($"[Drone {drone_id}] fire_missile: insufficient battery.\n");
            return 0;
        }

        if (_hasMissileTarget || _hasCannonTarget) return 0; // already rotating
        if (!Attack_Timer.IsStopped()) return 0;

        if (rocket == null) {
            HostPrint("fire_missile: no rocket PackedScene assigned\n");
            return 0;
        }

        _battery -= MISSILE_DRAIN;
        CalculatePowerDraw(MISSILE_DRAIN);
        _missileTarget = new Vector2(x, y);
        _hasMissileTarget = true;
        return 1;
    }

    public unsafe void HostGetPower(IntPtr buffer_ptr)
    {
        FfiPowerState* buffer = (FfiPowerState*)buffer_ptr;
        buffer->battery = _battery;
        buffer->draw = _current_draw;
    }

    public void HostFollow(int index)
    {
        if (_low_power)
        {
            HostPrint("follow: unavailable in low power mode.\n");
            return;
        }
        if (index >= 0 && index < LastScanResults.Count)
        {
            Node2D target = LastScanResults[index];
            _follow_target = target;
        }
    }

    public int HostIsFollowing()
    {
        return _follow_target != null ? 1 : 0;
    }

    public int HostDropCargo(int index, int amount)
    {
        if (inventory == null) return 0;

        if (_current_station == null || _current_station.station_inventory == null)
        {
            HostPrint("drop_cargo: no station in range.\n");
            HostPrint($"{_current_station}");
            return 0;
        }

        int i = 0;
        foreach (var slot in inventory.slots)
        {
            if (slot == null || slot.item == null) continue;

            if (i == index)
            {
                int dropped = Math.Min(amount, slot.amount);
                InventoryItem item = slot.item;

                slot.amount -= dropped;
                if (slot.amount <= 0) slot.item = null;
                inventory.EmitSignal(Inventory.SignalName.Update);

                for (int j = 0; j < dropped; j++) _current_station.station_inventory.insert(item);

                return dropped;
            }
            i++;
        }
        HostPrint($"drop_cargo: invalid index {index}\n.");
        return 0;
    }
}