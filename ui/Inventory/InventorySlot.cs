using Godot;
using System;

public partial class InventorySlot : Panel
{
	private TextureRect _item_texture;
	private Label _amount_text;
	private ColorRect _highlight;
	private ItemInSlot _current_slot_data;
	private const int MAX_STACK_SIZE = 256;
	
	private int _index_in_array;
	private string _name = "";
	
	[Export]
	public Inventory inventory;
	
	public Inventory shift_target_inventory;
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_item_texture = GetNode<TextureRect>("MarginContainer/ItemTexture");
		_amount_text = GetNode<Label>("AmountText");
		_highlight = GetNode<ColorRect>("Highlight");
		
		// Ensure this is called AFTER _amount_text is initialized.
		_labelInit();
		
		MouseEntered += _makeHighlightVisible;
		MouseExited += _makeHighlightNotVisible;
		
		MouseEntered += _displayTooltip;
		MouseExited += _hideTooltip;
		
	}

	//////////////////////////////////////////
	/// PRIVATE METHODS
	//////////////////////////////////////////
	private void _labelInit() {
		double height = GetParent<Control>().Size.Y;
		
		var settings = new LabelSettings();
		settings.FontSize = (int)(height * 0.035f);
		
		_amount_text.LabelSettings = settings;
	}
	
	private void _makeHighlightVisible() {
		_highlight.Visible = true;
	}
	
	private void _makeHighlightNotVisible() {
		_highlight.Visible = false;
	}
	
	private void _displayTooltip() {
		if (_name == "" || GlobalHand.Instance.isHolding()) {
			return;
		}
		
		TooltipSystem.Instance.ShowTooltip(_name, GetGlobalMousePosition());
	}
	
	private void _hideTooltip() {
		TooltipSystem.Instance.HideTooltip();
	}
	
	private bool _isStackable(ItemInSlot held, ItemInSlot target) {
		if (held == null || target == null) return false;
		if (held.item == null || target.item == null) return false;
		
		return (held.item.name == target.item.name) && (target.amount < MAX_STACK_SIZE);
	}
	
	private void _shiftTransfer() {
		ItemInSlot current_slot_data = inventory.slots[_index_in_array];
		if (current_slot_data.item == null) {
			return;
		}

		Inventory target_inv = null;

		if (inventory == GlobalHand.Instance.player_inventory) {
			target_inv = GlobalHand.Instance.second_active_inventory; 
		} else {
			target_inv = GlobalHand.Instance.player_inventory;
		}

		if (target_inv != null) {
			for (int i = 0; i < current_slot_data.amount; i++) {
				target_inv.insert(current_slot_data.item);
			}
			
			current_slot_data.item = null;
			current_slot_data.amount = 0;
			
			inventory.EmitSignal(Inventory.SignalName.Update);
			target_inv.EmitSignal(Inventory.SignalName.Update);
		}
	}
	//////////////////////////////////////////
	/// PUBLIC METHODS
	//////////////////////////////////////////
	public void setSlotIndex(int index) {
		_index_in_array = index;
	}
	
	public void update(ItemInSlot slot) {
		_current_slot_data = slot;
		
		if (slot == null || slot.item == null) {
			_item_texture.Visible = false;
			_amount_text.Visible = false;
			_name = "";
		} else {
			_name = slot.item.name;
			_item_texture.Visible = true;
			_item_texture.SetTexture(slot.item.sprite);
			_amount_text.Visible = true;
			_amount_text.Text = slot.amount.ToString();
		}
		
	}
	
	public override void _GuiInput(InputEvent @event) {
		if (@event is InputEventMouseButton mouseButtonEvent) {
			if (mouseButtonEvent.Pressed) {
				if (mouseButtonEvent.ButtonIndex == MouseButton.Left &&
				Input.IsKeyPressed(Key.Shift)) {
					_shiftTransfer();
					return;
				}
				if (mouseButtonEvent.ButtonIndex == MouseButton.Left ) {
					_hideTooltip();
					
					ItemInSlot held_item = GlobalHand.Instance.getHeldStack();
					ItemInSlot current_item = inventory.slots[_index_in_array];
					
					// Check if both items are of the same type
					if (_isStackable(held_item, current_item)) {
						
						int space_remaining = MAX_STACK_SIZE - current_item.amount;
						int amount_to_transfer = 
							(held_item.amount < space_remaining) ? held_item.amount : space_remaining;
						
						current_item.amount += amount_to_transfer;
						held_item.amount -= amount_to_transfer;
						
						update(current_item);
						GlobalHand.Instance.updateHeldStack();
					} else {
					
						inventory.slots[_index_in_array] = GlobalHand.Instance.swap(
							inventory.slots[_index_in_array],
							_item_texture.Size
						);

						update(inventory.slots[_index_in_array]);
						inventory.EmitSignal(Inventory.SignalName.Update);
					}
				} else if (mouseButtonEvent.ButtonIndex == MouseButton.Right) {
				}
			}
		}
	}
}
