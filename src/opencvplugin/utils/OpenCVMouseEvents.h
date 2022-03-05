#pragma once

#include <stdio.h>
#include <iostream>
#include <fstream>
#include <string.h>
#include <vector>
#include <ostream>
//#include <sofa/core/objectmodel/Link.h>
#include <opencvplugin/BaseOpenCVData.h>

namespace sofa {

namespace opencvplugin {

namespace utils {

namespace mouseevents {

void init () ;

void draw_box(cv::Mat & _img, cv::Rect rect) ;
void draw_point(cv::Mat & img, cv::Point pt) ;

void my_mouse_box_callback( int event, int x, int y, int /*flags*/, void* param ) ;
void my_mouse_point_callback( int event, int x, int y, int /*flags*/, void* param ) ;

std::vector<cv::Point> pointsDrawer (const char* title, cv::Mat frame) ;
cv::Rect rectangleDrawer (const char* title, cv::Mat frame) ;

// sets up loop
// enables us to interact with the image, depending on mouse callback definition
void mouseEventLoop (const char* title, cv::MouseCallback mycallback, cv::Mat & frame) ;

} // namespace mouseevents

} // namespace utils

} // namespace opencvplugin

} // namespace sofa
