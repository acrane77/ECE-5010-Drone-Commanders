using Godot;
using System;

public partial class UpgradesUi : Control
{
	private static readonly PackedScene _upgrade_panel_scene =
		GD.Load<PackedScene>("res://Scenes/upgrade_panel.tscn");
	
	private Godot.Collections.Array<UpgradeData> _player_upgrades;
	private Godot.Collections.Array<UpgradeData> _drone_upgrades;
	private Godot.Collections.Array<UpgradeData> _space_station_upgrades;
	private HBoxContainer _upgrade_types;
	private Button _close_button;
	private Inventory _inventory;
	private DroneSpawner _drone_spawner;
	
	private Godot.Collections.Array<UpgradeData> _createPlayerUpgrades() {
		return new Godot.Collections.Array<UpgradeData> {
			new UpgradeData {
				upgrade_name = "Speed",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Iron",
								amount = 20
							},
							new ResourceCost {
								resource_name = "Copper",
								amount = 15
							},
							new ResourceCost {
								resource_name = "Nitrogen",
								amount = 10
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Aluminum",
								amount = 30
							},
							new ResourceCost {
								resource_name = "Oil",
								amount = 30
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Iron",
								amount = 200
							},
							new ResourceCost {
								resource_name = "Lithium",
								amount = 50
							},
							new ResourceCost {
								resource_name = "Gold",
								amount = 20
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Methane",
								amount = 1000
							},
							new ResourceCost {
								resource_name = "Heavy Water",
								amount = 200
							},
							new ResourceCost {
								resource_name = "Uranium",
								amount = 100
							}
						}
					},
				}
				
			},
			new UpgradeData {
				upgrade_name = "Item Stack Size",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Iron",
								amount = 30
							},
							new ResourceCost {
								resource_name = "Helium",
								amount = 20
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Carbon",
								amount = 50
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Carbon",
								amount = 200
							},
							new ResourceCost {
								resource_name = "Hydrogen",
								amount = 50
							},
							new ResourceCost {
								resource_name = "Titanium",
								amount = 50
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Liquid Hydrogen",
								amount = 200
							},
							new ResourceCost {
								resource_name = "Methane",
								amount = 1000
							},
							new ResourceCost {
								resource_name = "Tungsten",
								amount = 300
							}
						}
					},
				}
				
			},
			new UpgradeData {
				upgrade_name = "Mining Upgrade",
				current_level = 1,
				max_level = 7,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Copper",
								amount = 30
							},
							new ResourceCost {
								resource_name = "Iron",
								amount = 30
							},
							new ResourceCost {
								resource_name = "Nitrogen",
								amount = 30
							},
							new ResourceCost {
								resource_name = "Helium",
								amount = 30
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Carbon",
								amount = 50
							},
							new ResourceCost {
								resource_name = "Acid",
								amount = 50
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Nickel",
								amount = 200
							},
							new ResourceCost {
								resource_name = "Oil",
								amount = 100
							},
							new ResourceCost {
								resource_name = "Oxygen",
								amount = 100
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Oil",
								amount = 500
							},
							new ResourceCost {
								resource_name = "Titanium",
								amount = 300
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Iron",
								amount = 2000
							},
							new ResourceCost {
								resource_name = "Titanium",
								amount = 1000
							},
							new ResourceCost {
								resource_name = "Water",
								amount = 500
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Water",
								amount = 750
							},
							new ResourceCost {
								resource_name = "Tungsten",
								amount = 500
							}
						}
					},
				}
			},
			new UpgradeData {
				upgrade_name = "Attack Damage",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Helium",
								amount = 50
							},
							new ResourceCost {
								resource_name = "Acid",
								amount = 25
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Methane",
								amount = 100
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Silicon",
								amount = 200
							},
							new ResourceCost {
								resource_name = "Ammonia",
								amount = 200
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Uranium",
								amount = 500
							},
							new ResourceCost {
								resource_name = "Xenon",
								amount = 500
							}
						}
					},
				}
			},
			new UpgradeData {
				upgrade_name = "Health",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Iron",
								amount = 100
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Oxygen",
								amount = 100
							},
							new ResourceCost {
								resource_name = "Nickel",
								amount = 100
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Titanium",
								amount = 200
							},
							new ResourceCost {
								resource_name = "Gold",
								amount = 100
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Tungsten",
								amount = 500
							},
							new ResourceCost {
								resource_name = "Argon",
								amount = 250
							}
						}
					},
				}
			},
		};
	}
	
	private Godot.Collections.Array<UpgradeData> _createDroneUpgrades() {
		return new Godot.Collections.Array<UpgradeData> {
			new UpgradeData {
				upgrade_name = "Battery Capacity",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Copper",
								amount = 20
							},
							new ResourceCost {
								resource_name = "Nitrogen",
								amount = 20
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Nickel",
								amount = 100
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Lithium",
								amount = 200
							},
							new ResourceCost {
								resource_name = "Gold",
								amount = 50
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Lithium",
								amount = 1000
							},
							new ResourceCost {
								resource_name = "Silicon",
								amount = 200
							},
							new ResourceCost {
								resource_name = "Ammonia",
								amount = 300
							}
						}
					},
				}
			},
			new UpgradeData {
				upgrade_name = "Mine Range",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Helium",
								amount = 50
							},
							new ResourceCost {
								resource_name = "Aluminum",
								amount = 20
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Hydrogen",
								amount = 75
							},
							new ResourceCost {
								resource_name = "Nickel",
								amount = 75
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Gold",
								amount = 200
							},
							new ResourceCost {
								resource_name = "Liquid Hydrogen",
								amount = 100
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Nickel",
								amount = 1000
							},
							new ResourceCost {
								resource_name = "Silicon",
								amount = 300
							},
							new ResourceCost {
								resource_name = "Xenon",
								amount = 300
							}
						}
					},
				}
			},
			new UpgradeData {
				upgrade_name = "Scan Range",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Copper",
								amount = 50
							},
							new ResourceCost {
								resource_name = "Helium",
								amount = 50
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Acid",
								amount = 75
							},
							new ResourceCost {
								resource_name = "Oxygen",
								amount = 75
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Lithium",
								amount = 250
							},
							new ResourceCost {
								resource_name = "Liquid Hydrogen",
								amount = 50
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Liquid Oxygen",
								amount = 500
							},
							new ResourceCost {
								resource_name = "Uranium",
								amount = 200
							},
							new ResourceCost {
								resource_name = "Argon",
								amount = 200
							}
						}
					},
				}
			},
			new UpgradeData {
				upgrade_name = "Mine Speed",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Iron",
								amount = 75
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Carbon",
								amount = 100
							},
							new ResourceCost {
								resource_name = "Oxygen",
								amount = 50
							},
							new ResourceCost {
								resource_name = "Methane",
								amount = 50
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Titanium",
								amount = 250
							},
							new ResourceCost {
								resource_name = "Liquid Hydrogen",
								amount = 250
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Liquid Oxygen",
								amount = 500
							},
							new ResourceCost {
								resource_name = "Heavy Water",
								amount = 250
							},
							new ResourceCost {
								resource_name = "Xenon",
								amount = 200
							}
						}
					},
				}
			},
			new UpgradeData {
				upgrade_name = "Mining Upgrade",
				current_level = 1,
				max_level = 7,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Iron",
								amount = 50
							},
							new ResourceCost {
								resource_name = "Nitrogen",
								amount = 50
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Aluminum",
								amount = 100
							},
							new ResourceCost {
								resource_name = "Acid",
								amount = 150
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Nickel",
								amount = 150
							},
							new ResourceCost {
								resource_name = "Methane",
								amount = 150
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Titanium",
								amount = 250
							},
							new ResourceCost {
								resource_name = "Lithium",
								amount = 250
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Gold",
								amount = 250
							},
							new ResourceCost {
								resource_name = "Water",
								amount = 250
							},
							new ResourceCost {
								resource_name = "Liquid Hydrogen",
								amount = 350
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Tungsten",
								amount = 500
							},
							new ResourceCost {
								resource_name = "Liquid Oxygen",
								amount = 600
							},
							new ResourceCost {
								resource_name = "Ammonia",
								amount = 500
							}
						}
					},
				}
			},
			new UpgradeData {
				upgrade_name = "Move Speed",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Aluminum",
								amount = 25
							},
							new ResourceCost {
								resource_name = "Hydrogen",
								amount = 25
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Oil",
								amount = 100
							},
							new ResourceCost {
								resource_name = "Methane",
								amount = 100
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Titanium",
								amount = 300
							},
							new ResourceCost {
								resource_name = "Water",
								amount = 150
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Silicon",
								amount = 500
							},
							new ResourceCost {
								resource_name = "Uranium",
								amount = 250
							},
							new ResourceCost {
								resource_name = "Argon",
								amount = 200
							}
						}
					},
				}
			},
			new UpgradeData {
				upgrade_name = "Item Stack Size",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Iron",
								amount = 50
							},
							new ResourceCost {
								resource_name = "Copper",
								amount = 50
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Helium",
								amount = 150
							},
							new ResourceCost {
								resource_name = "Nickel",
								amount = 100
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Titanium",
								amount = 150
							},
							new ResourceCost {
								resource_name = "Liquid Oxygen",
								amount = 150
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Tungsten",
								amount = 1000
							},
							new ResourceCost {
								resource_name = "Uranium",
								amount = 500
							},
							new ResourceCost {
								resource_name = "Xenon",
								amount = 500
							}
						}
					},
				}
			},
			new UpgradeData {
				upgrade_name = "Build New Drone",
				current_level = 1,
				max_level = 1,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Iron",
								amount = 100
							},
							new ResourceCost {
								resource_name = "Copper",
								amount = 50
							}
						}
					}
				}
			},
			new UpgradeData {
				upgrade_name = "Attack Damage",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Iron",
								amount = 50
							},
							new ResourceCost {
								resource_name = "Helium",
								amount = 75
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Acid",
								amount = 150
							},
							new ResourceCost {
								resource_name = "Oil",
								amount = 100
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Titanium",
								amount = 250
							},
							new ResourceCost {
								resource_name = "Liquid Hydrogen",
								amount = 150
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Tungsten",
								amount = 1000
							},
							new ResourceCost {
								resource_name = "Uranium",
								amount = 750
							},
							new ResourceCost {
								resource_name = "Xenon",
								amount = 1000
							}
						}
					},
				}
			},
			new UpgradeData {
				upgrade_name = "Health",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Iron",
								amount = 50
							},
							new ResourceCost {
								resource_name = "Nitrogen",
								amount = 50
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Hydrogen",
								amount = 100
							},
							new ResourceCost {
								resource_name = "Nickel",
								amount = 100
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Titanium",
								amount = 100
							},
							new ResourceCost {
								resource_name = "Tungsten",
								amount = 300
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Uranium",
								amount = 2000
							}
						}
					},
				}
			},
		};
	}
	
	private Godot.Collections.Array<UpgradeData> _createSpaceStationUpgrades() {
		return new Godot.Collections.Array<UpgradeData>  {
			new UpgradeData {
				upgrade_name = "Charging Bay",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Aluminum",
								amount =  75
							},
							new ResourceCost {
								resource_name = "Acid",
								amount = 75
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Nickel",
								amount = 150
							},
							new ResourceCost {
								resource_name = "Lithium",
								amount = 100
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Gold",
								amount = 300
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Lithium",
								amount = 1000
							},
							new ResourceCost {
								resource_name = "Silicon",
								amount = 500
							}
						}
					},
				}
			},
			new UpgradeData {
				upgrade_name = "Item Stack Size",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Iron",
								amount =  75
							},
							new ResourceCost {
								resource_name = "Nitrogen",
								amount = 75
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Aluminum",
								amount = 200
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Titanium",
								amount = 300
							},
							new ResourceCost {
								resource_name = "Liquid Oxygen",
								amount = 300
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Tungsten",
								amount = 550
							},
							new ResourceCost {
								resource_name = "Heavy Water",
								amount = 500
							}
						}
					},
				}
			},
			new UpgradeData {
				upgrade_name = "Space Station",
				current_level = 1,
				max_level = 5,
				levels = new Godot.Collections.Array<UpgradeLevelData> {
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Iron",
								amount =  200
							},
							new ResourceCost {
								resource_name = "Nitrogen",
								amount = 200
							},
							new ResourceCost {
								resource_name = "Helium",
								amount = 200
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Aluminum",
								amount = 300
							},
							new ResourceCost {
								resource_name = "Hydrogen",
								amount = 250
							},
							new ResourceCost {
								resource_name = "Nickel",
								amount = 200
							},
							new ResourceCost {
								resource_name = "Oil",
								amount = 400
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Titanium",
								amount = 750
							},
							new ResourceCost {
								resource_name = "Gold",
								amount = 750
							}
						}
					},
					new UpgradeLevelData {
						costs = new Godot.Collections.Array<ResourceCost> {
							new ResourceCost {
								resource_name = "Liquid Oxygen",
								amount = 2000
							},
							new ResourceCost {
								resource_name = "Heavy Water",
								amount = 2000
							},
							new ResourceCost {
								resource_name = "Uranium",
								amount = 2000
							},
							new ResourceCost {
								resource_name = "Liquid Oxygen",
								amount = 2000
							},
							new ResourceCost {
								resource_name = "Xenon",
								amount = 2000
							}
						}
					},
				}
			},
		};
	}
	
	private void _onUpgradeRequested(UpgradeData upgrade_data, UpgradeBar bar) {
		
		// Special case where the level doesn't increment.
		if (upgrade_data.upgrade_name == "Build New Drone") {
			UpgradeLevelData nxt = upgrade_data.levels[0];
			foreach (ResourceCost cost in nxt.costs) {
				if (!_inventory.hasResource(cost.resource_name, cost.amount)) return;
			}
			foreach (ResourceCost cost in nxt.costs) {
				_inventory.deductResource(cost.resource_name, cost.amount);
			}
			_drone_spawner.makeNewDrone();
			return;
		}
		
		if (upgrade_data.current_level >= upgrade_data.max_level) {
			return;
		}

		UpgradeLevelData next = upgrade_data.levels[upgrade_data.current_level - 1];

		foreach (ResourceCost cost in next.costs) {
			if (!_inventory.hasResource(cost.resource_name, cost.amount)) {
				return;
			}
		}

		foreach (ResourceCost cost in next.costs) {
			_inventory.deductResource(cost.resource_name, cost.amount);
		}

		upgrade_data.current_level++;
		bar.refresh();
		_applyUpgrade(upgrade_data);
	}
	
	private void _applyUpgrade(UpgradeData upgrade_data) {
		switch (upgrade_data.upgrade_name) {
			case "Speed":
				GD.Print("Upgraded Speed!");
				GlobalEvents.Instance.player.movement_speed += 1000.0f;
				break;
		}
	}
	
	private void _onCloseButtonPressed() {
		GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.CloseUpgrades);
	}
	
	public override void _Ready() {
		
		_upgrade_types = GetNode<HBoxContainer>("%UpgradeTypes");
		_close_button = GetNode<Button>("%CloseButton");
		_close_button.Pressed += _onCloseButtonPressed;
		_drone_spawner = GetNode<DroneSpawner>("DroneSpawner");
		
		_player_upgrades = _createPlayerUpgrades();
		_drone_upgrades = _createDroneUpgrades();
		_space_station_upgrades = _createSpaceStationUpgrades();
		
		UpgradePanel player_panel = _upgrade_panel_scene.Instantiate<UpgradePanel>();
		UpgradePanel drone_panel = _upgrade_panel_scene.Instantiate<UpgradePanel>();
		UpgradePanel space_station_panel = _upgrade_panel_scene.Instantiate<UpgradePanel>();
		
		player_panel.UpgradeRequested += _onUpgradeRequested;
		drone_panel.UpgradeRequested += _onUpgradeRequested;
		space_station_panel.UpgradeRequested += _onUpgradeRequested;
		
		_upgrade_types.AddChild(player_panel);
		_upgrade_types.AddChild(drone_panel);
		_upgrade_types.AddChild(space_station_panel);
		
		player_panel.setup("Player Upgrades", _player_upgrades);
		drone_panel.setup("Drone Upgrades", _drone_upgrades);
		space_station_panel.setup("Space Station Upgrades", _space_station_upgrades);
	}
	
	public void setInventory(Inventory inventory) {
		_inventory = inventory;
	}
}
