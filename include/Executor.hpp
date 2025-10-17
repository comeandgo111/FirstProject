#pragma once
#include <string>

namespace adas
{
    /* 汽车姿态 */
    struct Pose
    {
        int x;      //x坐标
        int y;      //y坐标
        char heading;  //'N','S','E','W'代表四个方向
    };

    /* 驾驶动作执行器接口 */
    class Executor
    {
    public:
        static Executor *NewExecutor(const Pose &pose = {0, 0, 'N'}) noexcept;

    public:
        Executor(void) = default;
        virtual ~Executor(void) = default;

        Executor(const Executor &) = delete;
        Executor &operator=(const Executor &) = delete;

    public:
        virtual Pose Query(void) const noexcept = 0;
        virtual void Execute(const std::string &commands) noexcept=0;
    };
}