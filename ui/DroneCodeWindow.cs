using Godot;
using System;

public partial class DroneCodeWindow : Window
{
	[Signal]
	public delegate void RunScriptRequestedEventHandler(string code);

	[Signal]
	public delegate void StopScriptRequestedEventHandler();

	private Button _code_save_button;
	private Button _code_run_button;
	private Button _code_stop_button;
	private CodeEdit _code_editor;
	
	private void _saveCode() {
		string code = _code_editor.GetText();
		GlobalEvents.Instance.selected_drone.script_code = code;
	}
	
	private void _WhenCodeSaveButtonPressed() {
		_saveCode();
	}

	private void _WhenCodeRunButtonPressed()
	{
		string code = _code_editor.GetText();
		EmitSignal(SignalName.RunScriptRequested, code);
	}

	private void _WhenCodeStopButtonPressed()
	{
		EmitSignal(SignalName.StopScriptRequested);
	}
	
	private void _OnVisibilityChanged() {
		GlobalEvents.Instance.objects_blocking_player_input += 
			Visible ? 1 : -1;
		if (Visible) {
			_code_editor.Text = GlobalEvents.Instance.selected_drone.script_code;
		}
	}

	private void HighlightSyntax()
	{
		CodeHighlighter highlighter = new CodeHighlighter();

		highlighter.NumberColor = new Color("#d19a66");
		highlighter.SymbolColor = new Color("#e2a441");
		highlighter.FunctionColor = new Color("#61afef");
		highlighter.MemberVariableColor = new Color("#e06c75");

		Color keywordColor = new Color("#c678dd");
		string[] keywords = { "if", "else", "while", "for", "break", "continue", "return", "sizeof", "struct", "int", "void", "char", "float", "bool", "string", "||", "&&", "true", "false" };

		foreach (string kw in keywords)
		{
			highlighter.AddKeywordColor(kw, keywordColor);
		}

		highlighter.AddColorRegion("\"", "\"", new Color("#98c379"));
		highlighter.AddColorRegion("'", "'", new Color("#98c379"));
		highlighter.AddColorRegion("//", "", new Color("#5c6370"), true);
	
		_code_editor.SyntaxHighlighter = highlighter;
	}

	private void _hideWindow() {
		Visible = false;
	}

	public override void _Ready()
	{
		_code_save_button = GetNode<Button>("%CodeSave"); 
		_code_run_button = GetNode<Button>("%CodeRun");
		_code_stop_button = GetNode<Button>("%CodeStop");
		_code_editor = GetNode<CodeEdit>("%CodeEditor");
		
		_code_save_button.Pressed += _WhenCodeSaveButtonPressed;
		_code_run_button.Pressed += _WhenCodeRunButtonPressed;
		GlobalEvents.Instance.HideCodeWindow += _hideWindow;
		_code_stop_button.Pressed += _WhenCodeStopButtonPressed;
		VisibilityChanged += _OnVisibilityChanged;

		HighlightSyntax();
	}
}
