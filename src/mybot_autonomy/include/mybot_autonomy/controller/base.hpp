#pragma once

#include "rclcpp/rclcpp.hpp"

#include <utility>

namespace mybot_autonomy
{
    struct BaseController
    {
    protected:
        rclcpp::Node::SharedPtr node_;

    public:
        explicit BaseController(rclcpp::Node::SharedPtr node)
        : node_(std::move(node))
        {
        }

        virtual ~BaseController() = default;
        
    };
    
} // namespace mybot_autonomy
