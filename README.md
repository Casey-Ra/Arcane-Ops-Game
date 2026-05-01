# Arcane Ops Game

UE5 third-person prototype for a modern shooter where guns are the primary damage source and magic is defensive/support-focused. The only high-damage spell is the ultimate.

## Current Prototype Scope

- Third-person over-the-shoulder character.
- Deterministic hitscan rifle with no bloom.
- Full-auto fire, magazine reload, fixed recoil pattern.
- Ward Shield blocks frontal damage while spending focus.
- Phase Step repositions the player without dealing damage.
- Mend restores health over time.
- Arc Lance ultimate damages enemies in a forward line.
- Basic enemy shooter with line-of-sight hitscan fire.
- Combat director that spawns an initial enemy wave automatically.
- Temporary on-screen debug readout for health, armor, focus, ammo, ultimate, and shield state.

## Controls

- `WASD`: Move
- `Mouse`: Look
- `Left Mouse`: Fire
- `Right Mouse`: Aim
- `R`: Reload
- `Q`: Ward Shield
- `Left Shift`: Phase Step
- `E`: Mend
- `F`: Arc Lance ultimate

## Unreal Editor Setup

1. Open `ArcaneOps.uproject` in Unreal Engine 5.
2. Let Unreal generate project files and compile the `ArcaneOps` module.
3. Create a new level named `PrototypeArena`.
4. Add simple floor, walls, and cover.
5. Press Play. The game mode will spawn `AOPlayerCharacter` as the default pawn and auto-spawn a combat director for the first enemy wave.

## Next Implementation Step

Create Blueprint children for:

- `BP_PlayerCharacter` from `AOPlayerCharacter`
- `BP_EnemyShooter` from `AOEnemyShooter`
- `BP_CombatDirector` from `AOCombatDirector`

Assign skeletal meshes, animations, muzzle VFX, shield VFX, Arc Lance VFX, and UI widgets there. Keep combat math in C++ until the loop is stable.
