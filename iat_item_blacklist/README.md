# IAT Item Blacklist Mod

Removes configured exact item class names from player inventories on dedicated
server connection and disconnection. Names are case-sensitive; listing a base
class does not blacklist all of its descendants. Server configuration is created
at `$profile:ItsATreeMods/ItemBlacklistConfig.json` with an empty list by default.

Engine-backed tests live in [tests](tests/README.md). Pack with RAG, then run from
the repository root in Git Bash:

```bash
./dayz-launch/dayz.sh autotest ./dayz-launch/profiles/item-blacklist
```
