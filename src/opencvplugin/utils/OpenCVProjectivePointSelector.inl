#pragma once

#include <qmath.h>
#include <sofa/core/objectmodel/KeypressedEvent.h>
#include <sofa/core/objectmodel/MouseEvent.h>
#include <sofa/core/visual/VisualParams.h>
#include <sofa/type/Quat.h>
#include <opencvplugin/utils/OpenCVMouseEvents.h>
#include <opencvplugin/utils/OpenCVProjectivePointSelector.h>
#include <sofa/simulation/VisualVisitor.h>
#include <stdio.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <string>

namespace sofa
{
namespace opencvplugin
{
namespace utils
{
OpenCVProjectivePointSelector::OpenCVProjectivePointSelector()
    : d_activated(initData(&d_activated, true, "activated", "boolean for activating or not event handling in this component"))
    , d_draw(initData(&d_draw, true, "draw", "boolean for drawing selected points"))
    , d_curr_image(initData(&d_curr_image, "image", "Current image"))
    , d_corners(initData(&d_corners, "corners", "data link to corners"))
    , d_pointsFilename(initData(&d_pointsFilename, "pointsFile", "Filename to read/write selected points"))
    , d_drawcolor(initData(&d_drawcolor, sofa::type::RGBAColor(1.0f, 1.0f, 1.0f, 1.0f), "drawcolor", "output color for the image"))
    , d_out_markers(initData(&d_out_markers, "markers", "output selected markers"))
    , d_out_contour(initData(&d_out_contour, "contour", "output selected contour"))
    , d_out_all(initData(&d_out_all, "all", "output all selected points"))
    , d_drawIndices(initData(&d_drawIndices, true, "drawIndices", "If true indexes are drawn on screen"))
{
    f_listening.setValue(true);
    updateViewPort();
}

void OpenCVProjectivePointSelector::init()
{
    loadPoints();
    update_all();
}

void OpenCVProjectivePointSelector::draw(const core::visual::VisualParams* vparams)
{
#ifdef NOT_COMPILING
    if (!d_activated.getValue()) return;
    updateViewPort();

    type::Vector3 C = d_corners.getValue().getOrigin();
    type::Vector3 X = d_corners.getValue().getX();
    type::Vector3 Y = d_corners.getValue().getY();

    double h = d_curr_image.getValue().getImage().rows;
    double w = d_curr_image.getValue().getImage().cols;

    if (f_listening.getValue() && d_draw.getValue())
    {
        size_t counter = 0;
        for (const type::Vector2& pt : d_out_all.getValue())
        {
            sofa::type::Vector3 point = C + X * (pt[0] / w) + Y * (pt[1] / h);
            vparams->drawTool()->drawSphere(point, 0.0038, type::RGBAColor::cyan());
            if (d_drawIndices.getValue())
            {
                vparams->drawTool()->draw3DText(point, 0.03, type::RGBAColor::cyan(), std::to_string(counter).c_str());
            }
            counter++;
        }
    }
#endif
}

void OpenCVProjectivePointSelector::update_all()
{
    const auto &markers = d_out_markers.getValue(), &contour = d_out_contour.getValue();
    auto& all = *d_out_all.beginEdit();
    all.clear();
    for (const auto& m : markers)
    {
        all.push_back(m);
    }
    for (const auto& c : contour)
    {
        all.push_back(c);
    }
    d_out_all.endEdit();
}

void OpenCVProjectivePointSelector::handleEvent(sofa::core::objectmodel::Event* event)
{
    if (!d_activated.getValue()) return;
    if (sofa::core::objectmodel::KeypressedEvent* ev = dynamic_cast<sofa::core::objectmodel::KeypressedEvent*>(event))
    {
        if (ev->getKey() == 'b' || ev->getKey() == 'B')
        {
            f_listening.setValue(!f_listening.getValue());
        }
        if (ev->getKey() == 'm' || ev->getKey() == 'M')
        {
            sofa::type::vector<type::Vector2>& points = *d_out_markers.beginEdit();
            if (points.size() > 0)
            {
                points.pop_back();
            }
            d_out_markers.endEdit();
            update_all();
        }
        else if (ev->getKey() == 'c' || ev->getKey() == 'C')
        {
            sofa::type::vector<type::Vector2>& points = *d_out_contour.beginEdit();
            if (points.size() > 0)
            {
                points.pop_back();
            }
            d_out_contour.endEdit();
            update_all();
        }
        else if (ev->getKey() == '+')
        {
            const auto& color = d_drawcolor.getValue();
            double a = color.a();
            if (a < 1.0) a += 0.1;
            a = std::min(a, 1.0);
            d_drawcolor.setValue(type::RGBAColor(color.r(), color.g(), color.b(), a));
        }
        else if (ev->getKey() == '-')
        {
            const auto& color = d_drawcolor.getValue();
            double a = color.a();
            if (a > 0.0) a -= 0.1;
            a = std::max(a, 0.0);
            d_drawcolor.setValue(type::RGBAColor(color.r(), color.g(), color.b(), a));
        }
        else if (ev->getKey() == 'd' || ev->getKey() == 'D')
        {
            dumpPointsFile();
        }
    }

    if (sofa::core::objectmodel::MouseEvent* ev = dynamic_cast<sofa::core::objectmodel::MouseEvent*>(event))
    {
        static bool rdown = false;
        static int num = 0;
        if (ev->getState() == sofa::core::objectmodel::MouseEvent::LeftPressed)
        {
            // save point coordinates
            sofa::type::vector<type::Vector2>& points = *d_out_markers.beginEdit();
            int y = ((double)ev->getPosY() / (double)v_height) * d_curr_image.getValue().getImage().rows;
            int x = ((double)ev->getPosX() / (double)v_width) * d_curr_image.getValue().getImage().cols;
            points.push_back(type::Vector2(x, y));
            d_out_markers.endEdit();
            update_all();
        }
        else if (ev->getState() == sofa::core::objectmodel::MouseEvent::Move)
        {
            // mouse moved
            if (rdown && num++ % 5 == 0)
            {
                // save point coordinates
                sofa::type::vector<type::Vector2>& points = *d_out_contour.beginEdit();
                int y = ((double)ev->getPosY() / (double)v_height) * d_curr_image.getValue().getImage().rows;
                int x = ((double)ev->getPosX() / (double)v_width) * d_curr_image.getValue().getImage().cols;
                points.push_back(type::Vector2(x, y));
                d_out_contour.endEdit();
                update_all();
            }
        }
        else if (ev->getState() == sofa::core::objectmodel::MouseEvent::RightPressed)
        {
            rdown = !rdown;
        }
        else if (ev->getState() == sofa::core::objectmodel::MouseEvent::RightReleased)
        {
            num = 0;
            rdown = !rdown;
        }
    }
}

bool OpenCVProjectivePointSelector::loadPoints()
{
    const std::string& filename = d_pointsFilename.getValue();
    sofa::type::vector<type::Vector2>& points = *d_out_markers.beginEdit();
    std::vector<double> invec;
    std::ifstream* infile;
    if (filename == "")
    {
        msg_warning("OpenCVProjectivePointSelector") << "File path is empty" << filename;
        return false;
    }
    infile = new std::ifstream(filename.c_str());
    if (!infile->is_open())
    {
        msg_error("OpenCVProjectivePointSelector") << "Error opening file " << filename;
        delete infile;
        infile = nullptr;
        return false;
    }
    bool eof = false;
    std::vector<double> values;
    values.resize(2);
    points.clear();
    while (!eof)
    {
        for (int i = 0; i < 2; i++)
        {
            eof = !((bool)((*infile) >> values[i]));
            if (eof) break;
        }
        if (!eof)
        {
            points.push_back(type::Vector2(values[0], values[1]));
        }
    }
    delete infile;
    return true;
}

bool OpenCVProjectivePointSelector::dumpPointsFile()
{
    const std::string& filename = d_pointsFilename.getValue();
    if (filename == "")
    {
        msg_warning("OpenCVProjectivePointSelector") << "File path is empty" << filename;
        return false;
    }
    std::ofstream* outfile = new std::ofstream(filename.c_str());
    if (!outfile->is_open())
    {
        msg_error("OpenCVProjectivePointSelector") << "Error creating file " << filename;
        delete outfile;
        return false;
    }
    // write any initial points
    const auto &markers = d_out_markers.getValue();
    //&contour = d_out_contour.getValue()
    for (const auto& m : markers)
    {
        (*outfile) << m << "\n";
    }
    delete outfile;
    return true;
}

void OpenCVProjectivePointSelector::updateViewPort()
{
    int viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    v_width = viewport[2];
    v_height = viewport[3];
}

}  // namespace utils

}  // namespace opencvplugin

}  // namespace sofa
