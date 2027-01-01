export module cppism.stc:units.UnitEngine;

namespace cppism::stc::units {
export class UnitEngine {
    bool _isActive;

  public:
    UnitEngine();

    UnitEngine(const UnitEngine &other);

    UnitEngine(UnitEngine &&other) noexcept;

    UnitEngine &operator=(const UnitEngine &other);

    UnitEngine &operator=(UnitEngine &&other) noexcept;

    virtual ~UnitEngine() noexcept;

    [[nodiscard]]
    bool isActive() const;

    void ensureActive() const;

    virtual bool tick() = 0;

    virtual void close();
};
}