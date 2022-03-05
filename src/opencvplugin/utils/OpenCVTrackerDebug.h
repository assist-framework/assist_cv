#include <opencvplugin/BaseOpenCVData.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa
{

namespace opencvplugin
{

namespace utils
{

class OpenCVTrackerDebug : public sofa::core::objectmodel::BaseObject {
public:

    Data<ImageData> d_image;
    Data<sofa::type::vector<type::Vector2> > d_in;
    DataCallback c_update;

    Data<ImageData> d_debudImg;

    OpenCVTrackerDebug()
    : d_image(initData(&d_image, "image", "Link to the image"))
    , d_in(initData(&d_in, "in", "Output position of the tracker"))
    , d_debudImg(initData(&d_debudImg, "debugImage", "Link to the image")) {
        c_update.addInputs({&d_image, &d_in});
        c_update.addCallback(std::bind(&OpenCVTrackerDebug::update,this));

        d_image.setGroup("Input");
        d_in.setGroup("Input");
    }

    void update() {
        const sofa::type::vector<type::Vector2> & in = d_in.getValue();
        const cv::Mat & in_image = d_image.getValue().getImage();

        cv::Mat & out_image = d_debudImg.beginEdit()->getImage();

        out_image.resize(in_image.rows,in_image.cols);

        for( size_t i = 0; i < in.size(); i++ ) {
            const type::Vector2 & ini = in[i];
            cv::Point2f p(ini[0],ini[1]);
            if (p.x>=0 && p.x<out_image.cols && p.y>=0 && p.y<out_image.rows)
            cv::circle(out_image,p, 2, cv::Scalar(255,0,0));
        }

        d_debudImg.endEdit();
    }
};

} // namespace controller

} // namespace component

} // namespace sofa

