#pragma once

#include <stdio.h>
#include <iostream>
#include <fstream>
#include <string.h>
#include <vector>
#include <ostream>
//#include <assist/core/Link.h>
#include <assist/opencv/data/BaseOpenCVData.h>

namespace assist::opencv::utils::mouseevents {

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

}
