using Godot;
using System;

public partial class Explosion : Area2D
{
	private CollisionShape2D Explosion_Collision;
	private GpuParticles2D Particles;
	
	public override void _Ready()
	{
		Particles = GetNode<GpuParticles2D>("Particles");
		Particles.Restart();
		Particles.Emitting = true;
		this.BodyEntered += on_body_entered;
	}
	
	private void on_body_entered(Node2D body)
	{
		if (body is Enemy enemy) enemy.damage(2);
		else if (body is Player player) player.damage(2);
		else if (body is Drone drone) drone.damage(2);
	}
	
	// Deletes the explosion after 0.5 secs
	private void on_timer_timeout()
	{
		QueueFree();
	}
}
