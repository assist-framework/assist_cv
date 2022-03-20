#pragma once

#include <sofa/type/Quat.h>
#include <opencvplugin/utils/OpenCVMouseEvents.h>
#include <opencvplugin/utils/OpenCVProjectivePointSelector.h>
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
    , d_drawcolor(initData(&d_drawcolor, sofa::type::Vector4(1.0f, 1.0f, 1.0f, 1.0f), "drawcolor", "output color for the image"))
    , d_out_markers(initData(&d_out_markers, "markers", "output selected markers"))
    , d_out_contour(initData(&d_out_contour, "contour", "output selected contour"))
    , d_out_all(initData(&d_out_all, "all", "output all selected points"))
    , d_drawIndices(initData(&d_drawIndices, true, "drawIndices", "If true indexes are drawn on screen"))
{}

void OpenCVProjectivePointSelector::init()
{
    loadPoints();
    update_all();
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

bool OpenCVProjectivePointSelector::loadPoints()
{
    const std::string& filename = d_pointsFilename.getValue();
    std::vector<type::Vector2>& points = *d_out_markers.beginEdit();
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

}  // namespace utils

}  // namespace opencvplugin

}  // namespace sofa
