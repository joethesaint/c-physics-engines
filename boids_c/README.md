# Boid Simulation (C + SDL2)

A classic flocking simulation implementing Craig Reynolds' Boid algorithm.

## Current Implementation
The simulation follows three fundamental rules:
1. **Cohesion**: Boids steer toward the average position of local neighbors.
2. **Alignment**: Boids steer toward the average velocity of local neighbors.
3. **Separation**: Boids maintain a protected range to avoid crowding.

### Technical Details
- **Complexity**: $O(N^2)$ - every boid checks against every other boid.
- **Boundary Handling**: Edge margin with a turn-back force.
- **Speed Control**: Enforced minimum and maximum speed.
- **Interactivity**: Real-time adjustment of cohesion and separation factors.

## Future Improvements (Advanced Branch)
- **Spatial Partitioning**: Use a Uniform Grid or Spatial Hash to achieve $O(N)$ performance.
- **Double Buffering**: Ensure state consistency during updates.
- **Toroidal Topology**: Implement screen wrapping for an infinite feel.
- **Field of View**: Limit vision to a specific angle.
- **Obstacle Avoidance**: Add static or dynamic obstacles.
