#pragma once
#include "mybot_autonomy/context.hpp"
#include <chrono>


namespace mybot_autonomy
{
    struct BaseBehavior
    {
    private:
        bool is_active_ = false;
        virtual void on_update(const Context &context) = 0;

    public:
        virtual ~BaseBehavior() = default;
        virtual void start(){
            is_active_ = true;
        };
        virtual void stop() {
            is_active_ = false;
        };
        virtual void update(const Context& context){
            on_update(context);
        };
    };

    class DeltaTimeManager {
    public:
        using Clock = std::chrono::steady_clock;

        double tick() {
            auto current_time = Clock::now();

            std::chrono::duration<double> elapsed =
                current_time - previous_time_;

            previous_time_ = current_time;

            return elapsed.count();
        }

    private:
        Clock::time_point previous_time_{Clock::now()};
    };

    
    class TimedBehavior : public BaseBehavior{
        private:
            DeltaTimeManager time_manager_;
        protected:
            double dt_{0.0};
        public:
            virtual void update(const Context& context) override{
                dt_ = time_manager_.tick();
                BaseBehavior::update(context);
            }

    };
} // namespace mybot_autonomy
