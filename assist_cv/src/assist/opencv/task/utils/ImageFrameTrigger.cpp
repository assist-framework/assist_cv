#include <assist/core/ObjectFactory.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>

#include <cmath>
#include <cstdint>

namespace assist::opencv::utils {

// Image acquisition can follow a simulation signal without acquiring a new
// frame at every step. A zero rate deliberately freezes the initial image.
class ImageFrameTrigger final : public core::SimpleTaskNode,
                                public core::TaskInput_OnAnySignal {
public:
    core::Params<double> p_updatesPerEvent;
    core::SignalOut<std::uint32_t> s_frame;

    ImageFrameTrigger()
        : core::TaskInput_OnAnySignal("signal", "Clock or simulation event")
        , p_updatesPerEvent(_init(1.0, "updatesPerEvent", "Fractional image updates per input event; zero freezes acquisition"))
        , s_frame(_init("frame", "Image acquisition request")) {}

    void on_any_signal() override {
        const double rate = p_updatesPerEvent.getValue();
        if (!(rate > 0.0) || !std::isfinite(rate)) return;
        m_fraction += rate;
        if (m_fraction < 1.0) return;
        m_fraction -= std::floor(m_fraction);
        s_frame.notify_event(++m_frame);
    }

    static const char* getDescription() {
        return "Advance image acquisition at a fractional rate relative to an external event source";
    }

private:
    double m_fraction = 0.0;
    std::uint32_t m_frame = 0;
};

static int imageFrameTriggerRegistration =
    core::ObjectFactory::RegisterObject().add<ImageFrameTrigger>();

} // namespace assist::opencv::utils
