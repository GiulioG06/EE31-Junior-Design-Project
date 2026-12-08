/*
 * lane_following.h
 * EE31 Junior Design Project
 * 
 * Defines pins and functions needed for lane following, using color sensing, 
 * collision avoidance, and motor control
 * Cleaned up on 12/1
 *
 * Authors: Brandon Douglas
 *          Dorian Kodesch
 *          Giulio Galloni
 *          Owen Lawler
 */

#ifndef LANE_FOLLOWING_H
#define LANE_FOLLOWING_H
 
#include <Arduino.h>

void lane_following_loop(String lane_color);

#endif