using Godot;
using System;

public partial class TestDroneSpawner : Node
{
	private CharacterBody2D _player;
	private DroneSpawner _drone_spawner;
	private Marker2D _spawn_point;
	private Vector2 _spawn_offset = new Vector2(150, 0);
	
	private Vector2 _getPlayerPosition() {
		return _player.GlobalPosition;
	}
	
	private void _setDroneSpawnLocation(Vector2 location) {
		if (_spawn_point != null) {
			_spawn_point.GlobalPosition = location + _spawn_offset;
		}
	}
	
	public override void _UnhandledInput(InputEvent @event) {
		if (@event.IsEcho()) {
			// Key is counted twice, return.
			return;
		}
		
		if (@event.IsActionPressed("test_spawn_drone")) {
			Vector2 player_pos = _getPlayerPosition();
			_setDroneSpawnLocation(player_pos);
			_drone_spawner.makeNewDrone();
		}
	}
	
	public override void _Ready(){
		_player = GetNode<CharacterBody2D>("Player_Body");
		_drone_spawner = GetNode<DroneSpawner>("DroneSpawner");
		_spawn_point = GetNode<Marker2D>("DroneSpawner/SpawnPoint");
	}
}
