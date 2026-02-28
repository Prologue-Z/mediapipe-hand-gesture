#include</home/lab_mr/ws_continuum_robot/src/continuum_dexterous_hand/include/continuum_dexterous_hand/dexterous_hand_control.h>

Dexrous_hand_control::Dexrous_hand_control(serial::Serial* ser)
{
    this->ser=ser;

    if(ser->isOpen())
    {
        cout<<"串口地址已传入"<<endl;
    }
}

void Dexrous_hand_control::set_servo_position(int id,int move_time,int position)
{
    vector<uint8_t> v_w = {0x55, 0x55, 0x08, 0x03, 0x01, 0x9, 0x00, 0x03, 0, 0x00};//初始命令

    //设置运动舵机的id
    v_w[7]=id;

    //设置运动所需时间
    v_w[5]=move_time%256;//时间低八位
    v_w[6]=move_time/256;//时间高八位

    //设置运动位置
    v_w[8]=position%256;//位置低八位
    v_w[9]=position/256;//位置高八位



    ser->write(v_w);//向串口发送指令
    // cout<<position<<endl;

}

void Dexrous_hand_control::set_bending_position_finger(int id,int move_time,int position)
{
    if(position>=0&&position<=1400)
    {
        position=2000-position;//这里进行了一个逻辑反转，舵机的位置数值越小手指的弯曲角度越大，但这个函数设置的位置数值越大手指弯曲越大
        // cout<<position<<endl;
        set_servo_position(id,move_time,position);//发送舵机运动指令
    }
    else
    {
        cout<<"手指弯曲位置设定值超出范围"<<endl;
        
    }
}

void Dexrous_hand_control::set_thumb_swing_position(int move_time,int position)
{
    if(position>=0&&position<=1000)
    {
        position=2000-position;//这里进行了一个逻辑反转，舵机的位置数值越小手指的弯曲角度越大，但这个函数设置的位置数值越大手指弯曲越大
        set_servo_position(1,move_time,position);//发送舵机运动指令
    }
    else
    {
        cout<<"拇指摆动位置设定值超出范围"<<endl;
        
    }
}

void Dexrous_hand_control::set_fingers_swing_position(int move_time,int position)
{
    if(position>=0&&position<=1000)
    {
        position=2000-position;//这里进行了一个逻辑反转，舵机的位置数值越小手指的弯曲角度越大，但这个函数设置的位置数值越大手指弯曲越大
        set_servo_position(0,move_time,position);//发送舵机运动指令
    }
    else
    {
        cout<<"拇指摆动位置设定值超出范围"<<endl;
        
    }
}