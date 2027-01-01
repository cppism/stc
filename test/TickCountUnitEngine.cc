export module cppism.stc.test:TickCountUnitEngine;
import :TickCountUnit;

import cppism.stc;

namespace cppism::stc {
using awaitables::SuspendedAwaitable;
using flows::StateFlow;
using misc::CallbackHandle;
using units::UnitEngine;

namespace test {
class TickCountUnitEngine : public UnitEngine, public TickCountUnit {
    std::uint8_t _current;
    std::uint8_t _max;
    std::queue<std::shared_ptr<CallbackHandle<std::uint8_t>>> _handles;

  public:
    explicit TickCountUnitEngine(const std::uint8_t max = std::numeric_limits<std::uint8_t>::max()) :
        UnitEngine(),
        _current(std::numeric_limits<std::uint8_t>::min()),
        _max(max) {
    }

    bool tick() override {
        if (_current++ == _max)
            throw std::out_of_range("Max value reached");
        popHandles([this](const CallbackHandle<std::uint8_t> &handle) -> void {
            handle.resume(_current);
        });
        return false;
    }

    void close() override {
        UnitEngine::close();
        popHandles([](const CallbackHandle<std::uint8_t> &handle) -> void {
            handle.resumeWithError(std::make_exception_ptr(CancellationException()));
        });
    }

    [[nodiscard]]
    Task<std::uint8_t> getNext() override {
        ensureActive();
        const std::shared_ptr<CallbackHandle<std::uint8_t>> callbackHandle(
            std::make_shared<CallbackHandle<std::uint8_t>>()
        );
        _handles.emplace(callbackHandle);
        co_return co_await SuspendedAwaitable<std::uint8_t>(callbackHandle);
    }

  private:
    void popHandles(const std::function<void(const CallbackHandle<std::uint8_t> &)> &action) {
        std::queue<std::shared_ptr<CallbackHandle<std::uint8_t>>> generation{};
        generation.swap(_handles);
        while (!generation.empty()) {
            action(*generation.front());
            generation.pop();
        }
    }
};
}
}