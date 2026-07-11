#pragma once

// 3-sample average distance reading from the lane-occupancy HC-SR04.
// Returns 999 if no valid echo was received.
int measureLaneDistanceCm();
