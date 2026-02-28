#include </home/lab_mr/ws_continuum_robot/src/continuum_dexterous_hand/include/continuum_dexterous_hand/dexterous_hand_control.h>

#include <serial/serial.h>
#include <ros/ros.h>
#include <iostream>
#include <sensor_msgs/Joy.h>

#include <Eigen/Dense>
using namespace Eigen;

// 全局变量
serial::Serial ser;
Dexrous_hand_control dexterous_hand(&ser);

int main(int argc, char **argv)
{
    ros::init(argc, argv, "continuum_dexterous_hand"); // 创建节点
    ros::NodeHandle nh;

    setlocale(LC_ALL, ""); // 中文支持

    // 串口设置
    try
    {
        ser.setPort("/dev/ttyUSB0");                                 // 设置端口号
        ser.setBaudrate(9600);                                       // 设置波特率
        serial::Timeout tout = serial::Timeout::simpleTimeout(1000); // 设置延时等待 ms
        ser.setTimeout(tout);
        ser.open(); // 打开串口
    }
    catch (serial::IOException &e)
    {
        ROS_ERROR_STREAM("无法打开串口 ");
        return -1;
    }

    if (ser.isOpen())
    {
        ; // 成功打开串口
        ROS_INFO("灵巧手通讯连接成功");
    }

    else
    {
        ROS_INFO("灵巧手通讯连接成功");
        return -1;
    }

    ///////////////////////////////////////////////运动示例
    ros::Rate r(1);

    // dexterous_hand.set_bending_position_finger(1,500,500);

    // for (int i = 0; i < 5; i++)
    // {
    //     dexterous_hand.set_bending_position_finger(3, 500, 100);
    //     dexterous_hand.set_bending_position_finger(4, 500, 100);

    //     r.sleep();

    //     dexterous_hand.set_bending_position_finger(3, 500, 1000);
    //     dexterous_hand.set_bending_position_finger(4, 500, 1000);
    //     r.sleep();
    // }

    // dexterous_hand.set_bending_position_finger(3, 500, 100);
    // dexterous_hand.set_bending_position_finger(4, 500, 100);

    ////////////////////

    // dexterous_hand.set_fingers_swing_position(500,500);//设置指间摆动位置

    // dexterous_hand.set_thumb_swing_position(200,500);//设置拇指摆动位置

    // dexterous_hand.set_bending_position_finger(3,500,500);//设置手指弯曲位置

    /////////////////复位
    dexterous_hand.set_bending_position_finger(3,500,0);//设置手指弯曲位置
    dexterous_hand.set_bending_position_finger(4,500,0);//设置手指弯曲位置
    dexterous_hand.set_bending_position_finger(5,500,0);//设置手指弯曲位置
    dexterous_hand.set_bending_position_finger(6,500,0);//设置手指弯曲位置


        /////////////////复位
    // dexterous_hand.set_bending_position_finger(3,500,1000);//设置手指弯曲位置
    // dexterous_hand.set_bending_position_finger(4,500,1000);//设置手指弯曲位置
    // dexterous_hand.set_bending_position_finger(5,500,1000);//设置手指弯曲位置
    // dexterous_hand.set_bending_position_finger(6,500,1000);//设置手指弯曲位置












}