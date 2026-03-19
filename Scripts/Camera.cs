using Godot;
using System;

public partial class Camera : Camera2D
{
	[Export] public Player Player_Body;
	
	private bool free;
	private Vector2 zoom;
	private Vector2 zoom_dif;
	private float zoom_speed;
	private float scroll;
	public bool _is_input_available;
	
	public override void _Ready()
	{
		this.Zoom = new Vector2(2.0f, 2.0f);
		zoom_speed = 1.0f;
		free = false;
		scroll = 0.0f;
		zoom = new Vector2(2.0f, 2.0f);
		zoom_dif = new Vector2(0.1f, 0.1f);
		
		_is_input_available = true;
	}

	public override void _Process(double delta)
	{
		if (Player_Body != null) _is_input_available = Player_Body._is_input_available;
		
		if (Input.IsActionJustPressed("free_cam") && _is_input_available) 
		{
			if (free) 
			{
				this.Zoom = zoom;
				scroll = 0;
				zoom_speed = 1.0f;
			}
			free = !free;
		}
		if (free  && _is_input_available) scroll = Input.GetAxis("zoom_in", "zoom_out");
		else scroll = 0;
			
		if (scroll != 0 )
		{
			if (scroll == 1 && this.Zoom.X < 5.5f) 
			{
				this.Zoom += zoom_dif;
				zoom_speed /= 1.04f;
			}
			else if (scroll == -1 && this.Zoom.X > 0.7f) 
			{
				this.Zoom -= zoom_dif;
				zoom_speed *= 1.04f;
			}
		}
		
		if (free)
		{
			if (_is_input_available) GlobalPosition += Input.GetVector("rotate_left", "rotate_right", "move_forwards", "move_backwards") * 6.5f * zoom_speed;
		}
		else GlobalPosition = Player_Body.GlobalPosition;
	}
}
