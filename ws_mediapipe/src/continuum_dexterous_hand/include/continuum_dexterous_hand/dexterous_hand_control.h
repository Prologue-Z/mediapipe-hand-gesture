/*
灵巧手控制库

*/


#include<serial/serial.h>
#include<vector>
#include<iostream>

using namespace std;

class Dexrous_hand_control
{
public:
Dexrous_hand_control(serial::Serial* ser);

void set_servo_position(int id,int move_time,int position);

void set_bending_position_finger(int id,int move_time,int position);

void set_thumb_swing_position(int move_time,int position);

void set_fingers_swing_position(int move_time,int position);


public:
serial::Serial* ser;
  
};


