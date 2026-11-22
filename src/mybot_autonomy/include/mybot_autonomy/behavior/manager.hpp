#pragma once

#include "mybot_autonomy/context.hpp"
#include "mybot_autonomy/behavior/base.hpp"
#include <string>
#include <unordered_map>
#include <optional>

namespace mybot_autonomy {

    class BehaviorManager
    {
    public:
        void registerBehavior(
            std::string name,
            std::unique_ptr<BaseBehavior> behavior);

        bool switchBehavior(std::string new_behaviour);

        void update(const Context& context);

    private:
        std::unordered_map<
            std::string,
            std::unique_ptr<BaseBehavior>
        > behaviors_;

        std::optional<std::string> current_type_;
    };
    
}