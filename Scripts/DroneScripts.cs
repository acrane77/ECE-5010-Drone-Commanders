// This file is for defining Drone scripts only
// For other drone implementations go to Drone.cs

using Godot;
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Reflection;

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

    // DllImports 
    [DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
    public static extern void init_callbacks(MineDelegate mine, ScanCountDelegate scanC, ScanFillDelegate scanF, PrintDelegate print, MoveDelegate move, StopDelegate stop, IsMovingDelegate is_moving);

    [DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern bool load(string sourceString);

    [DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
    public static extern bool tick(float delta);

    [DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr getError();

    [DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
    public static extern void sync_drone_state(float x, float y, float dx, float dy, int health, int battery, int cargo, int max_cargo);

    [DllImport("c_interpreter", CallingConvention = CallingConvention.Cdecl)]
    public static extern void execute_main();

    // FFI structs 
    [StructLayout(LayoutKind.Sequential)]
    public struct FfiScanResults
    {
        public int id;
        public int type;
        public float distance;
    }

    // Delegate fields 
    private MineDelegate _mineCallback;
    private ScanCountDelegate _scanCountCallback;
    private ScanFillDelegate _scanFillCallback;
    private PrintDelegate _printCallback;
    private MoveDelegate _moveCallback;
    private StopDelegate _stopCallback;
    private IsMovingDelegate _isMovingCallback;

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

        init_callbacks(_mineCallback, _scanCountCallback, _scanFillCallback, _printCallback, _moveCallback, _stopCallback, _isMovingCallback);
    }

    // Tick the scripts
    private void TickScripts(float delta)
    {
        if (!_isScriptLoaded) return;

        sync_drone_state(
            GlobalPosition.X, GlobalPosition.Y,
            Velocity.X, Velocity.Y,
            health,
            100, // battery placeholder
            0, // cargo placeholder
            100 // max_cargo placeholder
        );

        bool success = tick(delta);
        if (!success) {
            string error = Marshal.PtrToStringAnsi(getError());
            GD.PrintErr($"[{Name}] C++ Runtime Error: {error}");
            _isScriptLoaded = false;
        }
    }

    // Public scripting API
    public void ReceiveScriptBroadcast(string code)
    {
        if (!IsSelected) return;

        bool success = load(code);

        if (!success) {
            string error = Marshal.PtrToStringAnsi(getError());
            GD.PrintErr($"[{Name}] C++ Load Error: {error}");
            _isScriptLoaded = false;
        } else {
            // Sync drone state before executing main so drone properties dont default before move() is called.
            sync_drone_state(GlobalPosition.X, GlobalPosition.Y, Velocity.X, Velocity.Y, health, 100, 0, 100);
            execute_main();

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
            Velocity = Vector2.Zero;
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
        _hasTarget = false;
        move = false;
        Velocity = Vector2.Zero;
    }

    private void HostPrint(string message)
    {
        GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.PrintToTerminal, message);
    }

    public int HostScanCount(float radius) 
    {
        return Scan(radius);
    }

    public unsafe void HostScanFill(IntPtr bufferPtr)
    {
        FfiScanResults* buffer = (FfiScanResults*)bufferPtr;
        for (int i = 0; i < LastScanResults.Count; i++) {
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

    private int HostMine(int targetId) 
    {
        return MineTarget(targetId);
    }

    private int HostIsMoving() 
    {
        return _hasTarget ? 1 : 0;
    }
}