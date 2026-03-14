using System;
using Godot;
using Wasmtime;

public class DroneScriptBinder
{
    private Drone _drone;

    public DroneScriptBinder(Drone drone)
    {
        _drone = drone;
    }

    public void BindDroneMethods(Linker linker, Store store)
    {
        linker.Define("env", "host_scan", Function.FromCallback<int, float, int>(store, (targetType, radius) =>
        {
            string groupName = "";
            if (targetType == 1) groupName = "asteroids";
            else if (targetType == 2) groupName = "enemies";
            else if (targetType == 3) groupName = "planets";
            else return 0; 

            _drone.LastScanResults.Clear();

            var nodes = _drone.GetTree().GetNodesInGroup(groupName);
            foreach (Node2D node in nodes) {
                float distance = _drone.GlobalPosition.DistanceTo(node.GlobalPosition);
                
                if (distance <= radius) {
                    _drone.LastScanResults.Add(node);
                }
            }

            GD.Print($"[{_drone.Name}] SCAN: Found {_drone.LastScanResults.Count} objects of type {targetType}.");
            
            return _drone.LastScanResults.Count;
        }));

        linker.Define("env", "host_mine", Function.FromCallback<int, int>(store, (targetId) =>
        {
            if (targetId >= 0 && targetId < _drone.LastScanResults.Count) 
            {
                Node2D target = _drone.LastScanResults[targetId];
                
                GD.Print($"[{_drone.Name}] MINE: Accepted command to mine {target.Name}!");                
                _drone.StartMining(target);
                
                return 1;
            }
            
            GD.PrintErr($"[{_drone.Name}] MINE: Failed. Invalid Target ID {targetId}.");
            return 0; 
        }));
    }
}