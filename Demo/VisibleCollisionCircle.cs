using Godot;
using System;

public partial class VisibleCollisionCircle : CollisionShape2D
{
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		QueueRedraw();
	}
	
	public override void _Draw()
	{
		Color color = new Color(0, 0.8f, 1f, 0.5f);
		if (Shape is CircleShape2D circle) DrawCircle(Vector2.Zero, circle.Radius, color);
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
}
