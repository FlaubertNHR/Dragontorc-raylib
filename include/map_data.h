#ifndef MAP_DATA_H
#define MAP_DATA_H

#include "types.h"

// =========================================================================
// SYMMETRIC POSITIONING HELPERS (X-axis centered at 0.0f)
// =========================================================================

// Direct positioning from room center (X = 0.0f)
#define POS_CENTER                     0.0f
#define POS_LEFT(dist)                (-(dist))
#define POS_RIGHT(dist)               (+(dist))

// Symmetric flanking around a reference point (e.g., torches flanking a door)
#define FLANK_LEFT(point, offset)     ((point) - (offset))
#define FLANK_RIGHT(point, offset)    ((point) + (offset))

// =========================================================================
// SCREEN PIXEL TO LOGICAL CONVERSION FOR SIDE DOORS
// =========================================================================

// Dynamic calculation of the side wall projection scale factor from config.h parameters
#define SIDE_WALL_DIAGONAL_FACTOR     (PROJECTION_SCALE * sqrtf(SIDE_WALL_INCLINATION_SLOPE * SIDE_WALL_INCLINATION_SLOPE + PROJECTION_Y_FACTOR * PROJECTION_Y_FACTOR))

// Converts desired screen pixel span to room logical Y-width for side wall doors
#define SIDE_DOOR_WIDTH_PX(px)        ((px) / SIDE_WALL_DIAGONAL_FACTOR)
// Converts desired screen pixel width to room logical X-width for back wall doors
#define BACK_DOOR_WIDTH_PX(px)        ((px) / PROJECTION_SCALE)

// =========================================================================
// ITEM & DECORATION QUICK CONSTRUCTORS
// =========================================================================

// Floor item constructor: (id, category, name, x, y, color)
#define FLOOR_ITEM(id, cat, name, x, y, color) \
    { (id), (cat), (name), (x), (y), false, WALL_BACK, 0.0f, true, (color), 0 }

// Wall-mounted item constructor on the back wall: (id, category, name, x, wallHeightOffset, color)
// Height is measured vertically above the floor line of the back wall (y = roomLength)
#define WALL_ITEM_BACK(id, cat, name, x, wallHeight, color) \
    { (id), (cat), (name), (x), 0.0f, true, WALL_BACK, (wallHeight), true, (color), 0 }

// Initializes room array and returns the configured room count
int LoadMapData(Room rooms[], int maxRooms);

#endif // MAP_DATA_H
