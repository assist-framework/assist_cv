#include <assist/utils/task/FreezeData.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

template<>
struct FreezeValueTraits<assist::opencv::OpenCVImageData> {
    static assist::opencv::OpenCVImageData copy(const assist::opencv::OpenCVImageData& source) {
        assist::opencv::OpenCVImageData frozen;
        frozen.copyFrom(source);
        return frozen;
    }
};

static int OpenCVImageFreezeDataClass = core::ObjectFactory::RegisterObject()
    .add<FreezeData<assist::opencv::OpenCVImageData>>();

} // namespace assist::utils
