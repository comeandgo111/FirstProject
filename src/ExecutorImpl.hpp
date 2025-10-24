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
    private:
        Pose pose;
        bool isfast;
    private:
        class MoveCommand final //定义一个嵌套类MoveCommand，完成Move动作（ M指令）
        {
            public:
                //执行Move动作，需要委托ExecutorImp&执行器来完成动作
                void DoOperate(ExecutorImpl& executor) const noexcept
                {
                    executor.Move();
                }
        };
    private:
        class TurnLeftCommand final //定义一个嵌套类TurnLeft，完成TurnLeft动作（ L指令）
        {
            public:
                void DoOperate(ExecutorImpl& executor) const noexcept
                {
                    executor.TurnLeft();
                }
        };
    private:
        class TurnRightCommand final //定义一个嵌套类TurnRight，完成TurnRight动作（ L指令）
        {
            public:
                void DoOperate(ExecutorImpl& executor) const noexcept
                {
                    executor.TurnRight();
                }
        };
    };
}