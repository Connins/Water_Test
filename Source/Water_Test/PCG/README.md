# PCG River System

## AProceduralRiverGenerator
The main actor you place in the level. No PCG graph required.

Place it on the landscape where you want the river to start. The actor traces downhill from its position using steepest descent and applies the resulting spline points directly to a target `AWaterBodyRiver`.

**Usage:**
1. Place the actor on the landscape at the river start point
2. Assign `Target River` in Details
3. Click `Generate`

**Tunable properties:**
- `Step Size` — distance between each traced step (cm)
- `Max Steps` — maximum river length in steps
- `Search Directions` — how many directions are sampled per step (more = smoother path)
- `Min Descent Per Step` — stops tracing when the terrain flattens out

---

## PCG Graph Elements
These are custom PCG node types intended for use inside a PCG Graph asset. They are designed for more advanced workflows where you want to extend the river generation — for example, spawning rocks along the bank, placing vegetation, or integrating with the Water Biome system.

### UPCGRiverSeedFromOwner
Outputs a single point at the owning PCG actor's world location. Use this as the first node in a river PCG graph so the actor's placement in the level defines the river start, no separate marker actor needed.

### UPCGRiverTraceElement
Takes a seed point as input and traces downhill across the landscape, outputting an ordered chain of points following the steepest descent. Exposes the same tunable properties as `AProceduralRiverGenerator`.

### UPCGApplyRiverSpline
Takes an ordered set of points and applies them as spline control points on a target `AWaterBodyRiver`. Assign the `Target River` reference on the node inside the graph.

**Example graph for rock spawning:**
```
PCGRiverSeedFromOwner → PCGRiverTraceElement → PCGApplyRiverSpline → [your rock spawning nodes]
```
