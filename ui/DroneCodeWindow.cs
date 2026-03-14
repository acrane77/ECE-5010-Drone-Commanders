using Godot;
using System;

public partial class DroneCodeWindow : Window
{
	[Signal]
	public delegate void RunScriptRequestedEventHandler(string code);
	private Button _code_save_button;
	private Button _code_run_button;
	private CodeEdit _code_editor;
	private void _SaveFile() {
		string code = _code_editor.GetText();
		
		using var file = FileAccess.Open("user://drone_code.c", FileAccess.ModeFlags.Write);
		file.StoreString(code);
	}
	
	private void _WhenCodeSaveButtonPressed() {
		// Save file
		_SaveFile();
	}

	private void _WhenCodeRunButtonPressed()
	{
		string code = _code_editor.GetText();
		EmitSignal(SignalName.RunScriptRequested, code);
	}
	
	private void _OnVisibilityChanged() {
		GlobalEvents.Instance.is_player_input_available = !Visible;
	}
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		// Get relevant nodes
		_code_save_button = GetNode<Button>("MarginContainer/VBoxContainer/ButtonsPanel/HBoxContainer/CodeSave");
		_code_run_button = GetNode<Button>("MarginContainer/VBoxContainer/ButtonsPanel/HBoxContainer/CodeRun");
		_code_editor = GetNode<CodeEdit>("MarginContainer/VBoxContainer/CodePanel/CodeEditor");
		
		_code_save_button.Pressed += _WhenCodeSaveButtonPressed;
		_code_run_button.Pressed += _WhenCodeRunButtonPressed;
		
		VisibilityChanged += _OnVisibilityChanged;
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
}
