#pragma once

#include "TRTypes.hpp"
#include "../pros/distance.hpp"

/**
 * @brief Abstract TitanReset sensor class to allow support for custom hardware.
 */
class tr_sensor_abstract
{
protected:
    /**
     * Offset vector of the TitanReset sensor.
     * X is the parrallel offset (the way it is facing) of the sensor from the center of the robot to the sensor
     * Y is the perpendicular offset (left or right of the way the sensor is facing) of the sensor from the center of the robot to the sensor
     */
    const tr_vector2 offset;

    /**
     * Protected constructor for use by subclasses only
     */
    tr_sensor_abstract(tr_vector2 voffset);

public:

    /**
     * @brief Distance read from the distance sensor as a confidence pair with angle of robot factored in and offset.
     * @note Data returned is in inches.
     * @return confidence and the distance reading and calculation.
     */
    virtual tr_distance distance(float heading) = 0;

    /**
     * @brief Distance read from the distance sensor as a confidence pair without factoring in heading.
     * @note Data returned is in inches.
     * @return confidence and the distance reading.
     */
    virtual tr_distance distance() = 0;

    /**
     * @breif Function mapping the heading into the domain of -45 to 45 degrees to use with trigonometric functions
     */
    static float relative_square(float heading);
};

/**
 * @brief Distance sensor wrapper class used for distance sensor resets.
 */
class tr_sensor : public pros::Distance, public tr_sensor_abstract
{
public:

    /**
     * @brief Constructor for TitanReset sensor.
     * @note Offsets should be done in inches.
     * @param off Offset of the sensor from the origin of the robot with X being in the parallel direction of the sensors facing, and Y being the perpendicular
     * @param port Port of the distance sensor.
     */
    tr_sensor(tr_vector2 off, int port);

    /**
     * @brief Distance read from the distance sensor as a confidence pair with angle of robot factored in and offset.
     * @note Data returned is in inches.
     * @return confidence and the distance reading and calculation.
     */
    virtual tr_distance distance(float heading) override;

    /**
     * @brief Distance read from the distance sensor as a confidence pair without factoring in heading.
     * @note Data returned is in inches.
     * @return confidence and the distance reading.
     */
    virtual tr_distance distance() override;
};