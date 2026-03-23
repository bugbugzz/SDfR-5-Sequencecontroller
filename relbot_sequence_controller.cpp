#include "steering.hpp"

// Add these to track the start time
rclcpp::Time start_time;
bool time_initialized = false;

SteerRelbot::SteerRelbot() : Node("steer_relbot") {
    // initialize topics
    RCLCPP_INFO(this->get_logger(), "Init");
    create_topics();
    RCLCPP_INFO(this->get_logger(), "Created Topics");

    //initialize timer
    timer_ = this->create_wall_timer(std::chrono::duration<double>(1.0/DEFAULT_SETPOINT_STREAM),
                                     std::bind(&SteerRelbot::timer_callback, this));
}

void SteerRelbot::create_topics() {
    left_wheel_topic_ = this->create_publisher<example_interfaces::msg::Float64>(
        "/input/left_motor/setpoint_vel", 1);

    right_wheel_topic_ = this->create_publisher<example_interfaces::msg::Float64>(
        "/input/right_motor/setpoint_vel", 1);
}

void SteerRelbot::calculate_velocity() {
    if (!time_initialized) {
        start_time = this->get_clock()->now();
        time_initialized = true;
    }

    rclcpp::Duration elapsed = this->get_clock()->now() - start_time;
    double seconds = elapsed.seconds();

    if (seconds < 4.0) {
        // drive Straight
        left_velocity = -5.0; 
        right_velocity = 5.0; 
    }
    else if (seconds < 5.2) { 
        // Turn Left 90 Degrees
        // tomuch lower value, to little increase
        left_velocity = 2.62; 
        right_velocity = 2.62; 
    }
    else if (seconds < 11) {
        // move forward again after the turn
        left_velocity = -5.0; 
        right_velocity = 5.0; 
    }
    else {
        // stand still
        left_velocity = 0.0;
        right_velocity = 0.0;
    }
}

void SteerRelbot::timer_callback() {
    // calculate velocity
    calculate_velocity();

    example_interfaces::msg::Float64 left_wheel;
    left_wheel.data = left_velocity;
    example_interfaces::msg::Float64 right_wheel;
    right_wheel.data = right_velocity;
    
    // publish velocity to simulator
    left_wheel_topic_->publish(left_wheel);
    right_wheel_topic_->publish(right_wheel);
}

int main(int argc, char *argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SteerRelbot>());
    rclcpp::shutdown();
    return 0;
}
