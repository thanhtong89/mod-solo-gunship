# mod-solo-gunship

An [AzerothCore](https://www.azerothcore.org/) module that makes the Icecrown Citadel Gunship Battle soloable by boosting Incinerating Blast damage when only one player is in the instance.

## How it works

The Gunship Battle ends when your side's cannons destroy the enemy ship. Cannon shots deal damage via **Incinerating Blast** (spells 69402/70175), scaled by accumulated cannon energy. In a raid this happens quickly; solo, the ship takes forever to die.

This module hooks into spell damage application and multiplies Incinerating Blast damage by a configurable factor whenever exactly one non-GM player is present in the instance, cutting the fight down to a reasonable length.

## Installation

1. Clone into your AzerothCore `modules/` directory:
   ```bash
   cd modules/
   git clone git@github.com:thanhtong89/mod-solo-gunship.git
   ```

2. Rebuild the worldserver.

3. Copy the config and adjust as needed:
   ```bash
   cp conf/mod_solo_gunship.conf.dist conf/mod_solo_gunship.conf
   ```

## Configuration

| Option | Default | Description |
|--------|---------|-------------|
| `SoloGunship.Enable` | `1` | Enable or disable the module |
| `SoloGunship.IncineratingBlastMultiplier` | `20.0` | Damage multiplier applied when solo |

The multiplier only activates when exactly one non-GM player is in the instance, so group runs are unaffected.
