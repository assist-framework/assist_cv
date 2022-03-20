#include <opencvplugin/utils/OpenCVMouseEvents.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace utils {

namespace mouseevents {

bool destroy;
cv::Rect box;
std::vector<cv::Point> points;
bool drawing_box ;

void init () {
    destroy=false ;
    drawing_box = false ;
}

// sets up loop
// enables us to interact with the image, depending on mouse callback definition
void mouseEventLoop (const char* title, cv::MouseCallback mycallback, cv::Mat & frame) {
    cv::setMouseCallback(title, mycallback, (void*)&frame) ;
    while (1) {
        cv::imshow(title, frame) ;
        int key = cv::waitKey(10);
        if ((char)key == 27 || destroy) {
        // if key == ESC
            cv::destroyWindow(title);
            break;
        }
    }
    cv::setMouseCallback(title, NULL, NULL);
}

std::vector<cv::Point> pointsDrawer (const char* title, cv::Mat frame) {
    mouseEventLoop(title, my_mouse_point_callback, frame);
    return points ;
}
cv::Rect rectangleDrawer (const char* title, cv::Mat frame) {
    mouseEventLoop(title, my_mouse_box_callback, frame);
    return box ;
}


void my_mouse_point_callback( int event, int x, int y, int /*flags*/, void* param ) {
    cv::Mat* frame = (cv::Mat*) param;

    cv::Point pt = cv::Point (x, y) ;
    static bool rbuttondown = false ;
    static int num = 0 ;
    switch( event ) {
        case cv::EVENT_MOUSEMOVE:
            if (rbuttondown && num++ % 5 == 0) {
                points.push_back(pt) ;
                draw_point(*frame, pt);
            }
        break;
        case cv::EVENT_LBUTTONDOWN:
            points.push_back(pt) ;
            draw_point(*frame, pt);
        break;
        case cv::EVENT_RBUTTONUP:
            num = 0 ;
            rbuttondown = !rbuttondown ;
        break ;
        case cv::EVENT_RBUTTONDOWN:
            rbuttondown = !rbuttondown ;
        break;
        default:
        break;
    }
}

void my_mouse_box_callback( int event, int x, int y, int /*flags*/, void* param ) {
    cv::Mat* frame = (cv::Mat*) param;

    switch( event ) {
        case cv::EVENT_MOUSEMOVE:
            if( drawing_box ) {
                box.width = x-box.x;
                box.height = y-box.y;
            }
        break;

        case cv::EVENT_LBUTTONDOWN:
            drawing_box = true;
            box = cv::Rect( x, y, 0, 0 );
        break;

        case cv::EVENT_LBUTTONUP:
            drawing_box = false;
            if( box.width < 0 ) {
                box.x += box.width;
                box.width *= -1;
            }

            if( box.height < 0 ) {
                box.y += box.height;
                box.height *= -1;
            }

            draw_box(*frame, box);
        break;

        case cv::EVENT_RBUTTONUP:
            destroy=true;
        break;

        default:
        break;
    }

}

void draw_point(cv::Mat & img, cv::Point pt) {
    cv::circle(
        img, // image
        pt, // center
        3, // radius
        cv::Scalar(255,0,0) // color
    ) ;
} // and others

void draw_box(cv::Mat & _img, cv::Rect rect) {
    cv::rectangle(
        _img,
        cv::Point(rect.x, rect.y),
        cv::Point(rect.x+rect.width, rect.y+rect.height),
        cv::Scalar(0,0,255),
        2);
    //cv::Rect rect2=cv::Rect(box.x,box.y,box.width,box.height);
    //cvSetImageROI(image, rect2);   //here I wanted to set the drawn rect as ROI
}


} // namespace opencvmousevents

} // namespace utils

} // namespace opencvplugin

} // namespace sofa
