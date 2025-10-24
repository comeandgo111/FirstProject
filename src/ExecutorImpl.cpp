#include "ExecutorImpl.hpp"
#include<memory>
#include <new>

namespace adas{
    ExecutorImpl::ExecutorImpl(const Pose &pose) noexcept :pose(pose) ,isfast(false) {}

    Pose ExecutorImpl::Query(void) const noexcept{
        return pose;
    }

    Executor *Executor::NewExecutor(const Pose &pose) noexcept{
        return new(std::nothrow) ExecutorImpl(pose); //只在C++17下有效
    }
    void ExecutorImpl::Execute(const std::string &commands) noexcept {
        for(const auto cmd : commands){
            std::unique_ptr<ICommand> cmder;
            if(cmd == 'F'){
                isfast = !isfast;
            }
            else if (isfast) {
                // 快速模式
                if (cmd == 'M') {
                    Move(); // 快速模式下移动两次
                    Move();
                } else if (cmd == 'L') {
                    Move(); // 快速模式下先移动一次
                    TurnLeft();
                } else if (cmd == 'R') {
                    Move(); // 快速模式下先移动一次
                    TurnRight();
                }
            } 
            else if(cmd == 'F'){
                    isfast = !isfast;
                }
            else{
                if(cmd == 'M'){
                    //智能指针指向子类MoveCommand实例
                    cmder = std::make_unique<MoveCommand>();
                }
                else if(cmd == 'L'){
                    cmder = std::make_unique<TurnLeftCommand>();
                }
                else if(cmd == 'R'){
                    cmder = std::make_unique<TurnRightCommand>();
                }
                
        
            if(cmder){
                cmder->DoOperate(*this);
            }
        }

        }
    }
    void ExecutorImpl::Move() noexcept
    {
        if (pose.heading == 'E') {
            ++pose.x;
        } 
        else if (pose.heading == 'W') {
            --pose.x;
        } 
        else if (pose.heading == 'N') {
            ++pose.y;
        } 
        else if (pose.heading == 'S') {
            --pose.y;
        }
    }
    void ExecutorImpl::TurnLeft() noexcept{
        if(pose.heading == 'E')      pose.heading = 'N';
        else if(pose.heading == 'W') pose.heading = 'S';
        else if(pose.heading == 'N') pose.heading = 'W';
        else if(pose.heading == 'S') pose.heading = 'E';
    }
    void ExecutorImpl::TurnRight() noexcept{
        if(pose.heading == 'E')      pose.heading = 'S';
        else if(pose.heading == 'W') pose.heading = 'N';
        else if(pose.heading == 'N') pose.heading = 'E';
        else if(pose.heading == 'S') pose.heading = 'W';
    }

}
