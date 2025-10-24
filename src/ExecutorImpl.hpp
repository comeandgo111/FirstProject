#pragma once
#include "Executor.hpp"
#include <string>

namespace adas
{
    class ExecutorImpl final : public Executor
    {
    public:
        explicit ExecutorImpl(const Pose& pose) noexcept;
        ~ExecutorImpl() noexcept = default;

        ExecutorImpl(const ExecutorImpl &) = delete;
        ExecutorImpl &operator=(const ExecutorImpl &) = delete;

    public:
        Pose Query(void) const noexcept override;
        void Execute(const std::string &commands) noexcept override;
    private:
        void Move(void) noexcept;
        void TurnLeft(void) noexcept;
        void TurnRight(void) noexcept;
        void Fast(void) noexcept; //切换加速状态
        bool IsFast(void) const noexcept;
    private:
        Pose pose;
        bool fast{false};
    private:
        class ICommand
        {
            public:
                virtual ~ICommand() noexcept = default;
                virtual void DoOperate(ExecutorImpl& executor) const noexcept = 0;
        };
    
    private:
        class MoveCommand final : public ICommand //定义一个嵌套类MoveCommand，完成Move动作（ M指令）
        {
            public:
                //执行Move动作，需要委托ExecutorImp&执行器来完成动作
                void DoOperate(ExecutorImpl& executor) const noexcept override
                {
                    executor.Move();
                    if(executor.IsFast())
                    {
                        executor.Move();
                    }
                }
        };
    private:
        class TurnLeftCommand final : public ICommand //定义一个嵌套类TurnLeft，完成TurnLeft动作（ L指令）
        {
            public:
                void DoOperate(ExecutorImpl& executor) const noexcept override
                {
                    if(executor.IsFast())
                    {
                        executor.Move();
                    }
                    executor.TurnLeft();
                }
        };
    private:
        class TurnRightCommand final : public ICommand //定义一个嵌套类TurnRight，完成TurnRight动作（ L指令）
        {
            public:
                void DoOperate(ExecutorImpl& executor) const noexcept override
                {
                    if(executor.IsFast())
                    {
                        executor.Move();
                    }
                    executor.TurnRight();
                }
        };
    private:
        class FastCommand final : public ICommand
        {
            void DoOperate(ExecutorImpl& executor) const noexcept override
                {
                    executor.Fast();
                }
        };
    };
}