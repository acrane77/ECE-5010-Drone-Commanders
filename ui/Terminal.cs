using Godot;
using System;

public partial class Terminal : CanvasLayer
{	
	private RichTextLabel _output;
	private LineEdit _input;
	private Control _window;
	private Control _title;
	private bool _dragging = false;
	private Vector2 _dragOffset;

	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_output = GetNode<RichTextLabel>("%Output");
		_input = GetNode<LineEdit>("%Input");
		_window = GetNode<Control>("%TerminalWindow");

		_input.FocusEntered += OnInputFocusEntered;
		_input.FocusExited += OnInputFocusExited;
		
		_window.Visible = false;
		var close = _window.GetNodeOrNull<Button>("%CloseButton");
		if (close != null)
		{
			close.Pressed += OnWindowClosed;
		}
		
		GlobalEvents.Instance.PrintToTerminal += PrintMessage;
		_input.TextSubmitted += OnInputSubmitted;
		
		_title = _window.GetNode<Control>("%Title");
		_title.GuiInput += OnTitleInput;
		_output.GuiInput += OnTerminalClicked;

		PrintMessage("C:\\DroneOS\\System32> Initializing terminal...\n");
	}
	
	private void OnTitleInput(InputEvent @event)
	{
		if (@event is InputEventMouseButton mb)
		{
			if (mb.ButtonIndex == MouseButton.Left)
			{
				_dragging = mb.Pressed;
				if (_dragging) _dragOffset = _window.GlobalPosition - mb.GlobalPosition;
			}
		}
		else if (@event is InputEventMouseMotion mm && _dragging)
		{
			_window.GlobalPosition = mm.GlobalPosition + _dragOffset;
		}
	}
	private void OnWindowClosed()
	{
		_window.Visible = false;
		_input.ReleaseFocus();
	}

	private void OnInputFocusEntered()
	{
		GlobalEvents.Instance.objects_blocking_player_input += 1;
	}

	private void OnInputFocusExited()
	{
		GlobalEvents.Instance.objects_blocking_player_input -= 1;
	}

	public override void _Input(InputEvent @event) 
	{
		if (@event.IsActionPressed("toggle_terminal")) 
		{
			if (!_window.Visible)
			{
				_window.Visible = true;
				_input.GrabFocus();
				_input.Clear();
			}
			else 
			{
				_window.Visible = false;
				_input.ReleaseFocus();
				_input.Clear();
			}
			GetViewport().SetInputAsHandled();
		}
	}

	private void PrintMessage(string message) 
	{

		message = message.Replace("\\n", "\n");
		message = message.Replace("\\t", "\t");
		
		if (message.Contains("Parse Error") || message.Contains("Runtime Error") || message.Contains("Fatal Load Error")) 
		{
			_output.AppendText($"[color=red]{message}[/color]");
		}

		else 
		{
			_output.AppendText(message);	
		}
	}

	private void OnInputSubmitted(string text)
	{
		if (!string.IsNullOrWhiteSpace(text)) 
		{
			PrintMessage($"\nC:\\DroneOS\\System32> {text}\n");
			
			// TODO interpreter call
		}

		_input.Clear();
		_input.GrabFocus();
	}
	
	private void OnTerminalClicked(InputEvent @event)
	{
		if (@event is InputEventMouseButton mb && mb.Pressed)
		{
			_input.GrabFocus();
		}
	}

	public override void _ExitTree()
	{
		GlobalEvents.Instance.PrintToTerminal -= PrintMessage;
	}
}
