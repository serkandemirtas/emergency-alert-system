#pragma once

// Takes 5 pulse readings and averages the valid ones (0-150 cm range).
// Returns 0 if fewer than 3 readings came back valid (noisy/no echo).
int measureDistanceCm();
