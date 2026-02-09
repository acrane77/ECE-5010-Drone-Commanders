using Godot;
using System;

public partial class Camera : Camera2D
{
	[Export] public CharacterBody2D Player_Body;
	
	private bool free;
	private Vector2 zoom;
	private Vector2 zoom_dif;
	private float scroll;
	
	public override void _Ready()
	{
		this.Zoom = new Vector2(3.0f, 3.0f);
		free = false;
		scroll = 0.0f;
		zoom = new Vector2(3.0f, 3.0f);
		zoom_dif = new Vector2(0.1f, 0.1f);
	}

	public override void _Process(double delta)
	{
		if (Input.IsActionJustPressed("free_cam")) 
		{
			if (free) 
			{
				this.Zoom = zoom;
				scroll = 0;
			}
			free = !free;
		}
		if (free) scroll = Input.GetAxis("zoom_in", "zoom_out");
			
		if (scroll != 0 )
		{
			if (scroll == 1 && this.Zoom.X < 4.2f) this.Zoom += zoom_dif;
			else if (scroll == -1 && this.Zoom.X > 1.8f) this.Zoom -= zoom_dif;
		}
		
		if (free) GlobalPosition += Input.GetVector("rotate_left", "rotate_right", "move_forwards", "move_backwards") * 6.5f;
		else GlobalPosition = Player_Body.GlobalPosition;
	}
}
