#include "mybot_autonomy/behavior/manager.hpp"


namespace mybot_autonomy {
    void BehaviorManager::registerBehavior(std::string name,
                std::unique_ptr<BaseBehavior> behavior)
    {
        
        behaviors_[name] = std::move(behavior);
    }

    bool BehaviorManager::switchBehavior(std::string new_behaviour)
    {
        // Check that the requested behavior exists first.
        auto new_behavior = behaviors_.find(new_behaviour);

        if (new_behavior == behaviors_.end())
        {
            return false;
        }

        // Don't restart an already active behavior.
        if (current_type_ && *current_type_ == new_behaviour)
        {
            return true;
        }

        // Stop the previous behavior.
        if (current_type_)
        {
            auto current = behaviors_.find(*current_type_);

            if (current != behaviors_.end())
            {
                current->second->stop();
            }
        }

        // Activate the new behavior.
        current_type_ = new_behaviour;
        new_behavior->second->start();

        return true;
    }

    void BehaviorManager::update(const Context& context)
    {
         
        if (!current_type_)
        {
            return;
        }

        auto current = behaviors_.find(*current_type_);
        
        if (current != behaviors_.end())
        {
            current->second->update(context);
        }
    }
}