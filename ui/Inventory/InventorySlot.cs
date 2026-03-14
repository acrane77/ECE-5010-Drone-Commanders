using Godot;
using System;

public partial class InventorySlot : Panel
{
	private TextureRect _item_texture;
	private Label _amount_text;
	
	public void update(ItemInSlot slot) {
		
		if (slot == null) {
			_item_texture.Visible = false;
			_amount_text.Visible = false;
		} else {
			_item_texture.Visible = true;
			_item_texture.SetTexture(slot.item.sprite);
			_amount_text.Visible = true;
			_amount_text.Text = slot.amount.ToString();
		}
		
	}
	
	private void _labelInit() {
		double height = GetParent<Control>().Size.Y;
		
		var settings = new LabelSettings();
		settings.FontSize = (int)(height * 0.03f);
		
		_amount_text.LabelSettings = settings;
	}
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_item_texture = GetNode<TextureRect>("MarginContainer/ItemTexture");
		_amount_text = GetNode<Label>("Label");
		
		// Ensure this is called AFTER _amount_text is initialized.
		_labelInit();
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
}
