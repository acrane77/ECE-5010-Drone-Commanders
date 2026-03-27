using Godot;
using System;
using System.Collections.Generic;

public partial class Minimap : Camera2D
{
	private bool free;
	private Vector2 zoom;
	private Vector2 zoom_dif;
	private float scroll;
	public bool _is_input_available;
	private Sprite2D Minimap_Player;
	public Sprite2D Minimap_Drone;
	public Sprite2D Minimap_Enemy;
	private Player Player_Body;
	public Dictionary<CharacterBody2D, Sprite2D> Body_List = new Dictionary<CharacterBody2D, Sprite2D>();
	
	public override void _Ready()
	{
		AddToGroup("minimap_camera");
		free = false;
		scroll = 0.0f;
		zoom = new Vector2(1.0f, 1.0f);
		zoom_dif = new Vector2(0.03f, 0.03f);
		_is_input_available = true;
		Minimap_Player = GetNode<Sprite2D>("Minimap_Player");
		Minimap_Drone = GetNode<Sprite2D>("Minimap_Drone");
		Minimap_Enemy = GetNode<Sprite2D>("Minimap_Enemy");
		Player_Body = GetTree().GetFirstNodeInGroup("player") as Player;
		var current_drones = GetTree().GetNodesInGroup("drones");
		foreach (Node body in current_drones)
		{
			if (body is Drone drone)
			{  
				drone.minimap = Add_Body(drone, true) as Minimap;
			}
		}
		var current_enemies = GetTree().GetNodesInGroup("enemies");
		foreach (Node body in current_enemies)
		{
			if (body is Enemy enemy)
			{
				enemy.minimap = Add_Body(enemy, false) as Minimap;
			}
		}
	}
	
	public Node Add_Body(CharacterBody2D body, bool drone)
	{
		Sprite2D minimap_body;
		if (Body_List.ContainsKey(body)) return this;
		if (drone) minimap_body = (Sprite2D)Minimap_Drone.Duplicate();
		else minimap_body = (Sprite2D)Minimap_Enemy.Duplicate();
		AddChild(minimap_body);
		minimap_body.GlobalPosition = body.GlobalPosition;
		minimap_body.Visible = true;
		Body_List.Add(body, minimap_body);
		return this;
	}
	
	public void Delete_Body(CharacterBody2D body)
	{
		if (!Body_List.ContainsKey(body)) return;
		Sprite2D temp = Body_List[body];
		Body_List.Remove(body);
		temp.QueueFree();
	}
	
	public override void _Process(double delta)
	{
		if (Player_Body != null) _is_input_available = Player_Body._is_input_available;
		if (_is_input_available)
		{
			if (Input.IsActionJustPressed("center")) this.Zoom = zoom;
			if (Input.IsActionJustPressed("free_cam")) free = !free;
			if (!free) scroll = Input.GetAxis("zoom_in", "zoom_out");
			else scroll = 0;
		}
		else scroll = 0;
		if (scroll != 0 )
		{
			if (scroll == 1 && this.Zoom.X < 2.0f) this.Zoom += zoom_dif;
			else if (scroll == -1 && this.Zoom.X > 0.15f) this.Zoom -= zoom_dif;
		}
		if (Player_Body != null)
		{
			GlobalPosition = Player_Body.GlobalPosition;
			Minimap_Player.GlobalPosition = GlobalPosition;
			Minimap_Player.Rotation = Player_Body.Rotation;
		}
		foreach (CharacterBody2D body in Body_List.Keys) Body_List[body].GlobalPosition = body.GlobalPosition;
	}
}
