using Godot;
using System;

public partial class SpaceStation : Area2D
{
	public Player Player_Body;
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		AddToGroup("station");
		
		Player_Body = null;
		
		this.BodyEntered += OnBodyEntered;
		this.BodyExited += OnBodyExited;
	}
	
	private void OnBodyEntered(Node2D body)
	{
		if (body is Player player) this.Player_Body = player;
	}
	
	private void OnBodyExited(Node2D body)
	{
		if (body is Player player) this.Player_Body = null;
	}
}
