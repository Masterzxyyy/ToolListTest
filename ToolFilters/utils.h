#pragma once
#include "IFilter.h"

inline double getDistance(cv::Point pointO, cv::Point pointA)
{
    double distance;

    distance = powf((pointO.x - pointA.x), 2) + powf((pointO.y - pointA.y), 2);

    distance = sqrtf(distance);

    return distance;
}

