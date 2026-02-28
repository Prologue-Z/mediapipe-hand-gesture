#!/usr/bin/env python
# -*- coding: utf-8 -*-
'''
 @file    :   joypub_node.py
 @brief   :   joypub节点->sub手掌掌根maker坐标,转换为连续体机器人末端joy控制信号并pub
 @author  :   Zhang Xu 
 @version :   1.0
 @time    :   2023/09/02 12:50:29
    
 Copyright (c) 2023 天津大学先进机构学及机器人学中心
'''

import rospy
from geometry_msgs.msg import Point
from sensor_msgs.msg import Joy

class joy_pub:
    def __init__(self):   
        self.point_sub = rospy.Subscriber("mark00point", Point, self.callback)
        self.joy_pub = rospy.Publisher("joy", Joy, queue_size=1)
        self.new_point_flag = False
        self.Point = Point()
        self.joy_msg = Joy()
        while not rospy.is_shutdown():        
            if not self.new_point_flag:
                continue
            else:
                self.new_point_flag = False
                delta_x = self.Point.x - 0.5;
                delta_y = self.Point.y - 0.5;
                
                # 初始化joy_msg
                self.joy_msg.axes = [0.0, 0.0, 0.0, 0.0, 0.0, 0.0]
                self.joy_msg.buttons = [0, 0, 0, 0, 0, 0, 0, 0]
                
                temp = 0.02

                if abs(delta_x)>temp and abs(delta_y)<temp:
                    if delta_x>0:
                        self.joy_msg.axes[4] = 1
                    elif delta_x<0:
                        self.joy_msg.axes[4] = -1
                elif abs(delta_x)<temp and abs(delta_y)>temp:
                    if delta_y>0:
                        self.joy_msg.axes[5] = -1
                    elif delta_y<0:
                        self.joy_msg.axes[5] = 1
                elif abs(delta_x)>=temp and abs(delta_y)>=temp:
                    if abs(delta_x)>abs(delta_y):
                        if delta_x>0:
                            self.joy_msg.axes[4] = 1
                        elif delta_x<0:
                            self.joy_msg.axes[4] = -1
                    if abs(delta_x)<=abs(delta_y):        
                        if delta_y>0:
                            self.joy_msg.axes[5] = -1
                        elif delta_y<0:
                            self.joy_msg.axes[5] = 1
                
                self.joy_pub.publish(self.joy_msg)

    def callback(self,data):
        self.new_point_flag = True        
        self.Point.x = data.x;
        self.Point.y = data.y;
        self.Point.z = data.z;


if __name__ == '__main__':
    try:
        # 初始化ros节点
        rospy.init_node("joypub")
        rospy.loginfo("Starting joypub node")  
        joy_pub()
        rospy.spin()
    except KeyboardInterrupt:
        print ("Shutting down joypub node.")