export module cppism.stc:Scope;
import :Task;
import :units.Unit;
import :units.UnitEngine;

namespace cppism::stc {
using units::Unit;
using units::UnitEngine;

export class Scope {
    std::vector<std::shared_ptr<UnitEngine>> _units;
    std::shared_ptr<ScopeContext> _context;
    std::deque<Task<>> _tasks;
    bool _isActive;

  public:
    Scope();

    Scope(std::initializer_list<std::shared_ptr<UnitEngine>> units);

    Scope(const Scope &other);

    Scope(Scope &&other) noexcept;

    Scope &operator=(const Scope &other);

    Scope &operator=(Scope &&other) noexcept;

    virtual ~Scope() noexcept;

    bool tick();

    void wait();

    void close();

    template <typename T, typename... Args>
        requires std::is_base_of_v<UnitEngine, T>
    void emplace(Args &&...args) {
        std::shared_ptr<T> unitEngine(std::make_shared<T>(std::forward<Args>(args)...));
        _units.push_back(unitEngine);
        if constexpr (std::is_base_of_v<Unit, T>)
            _context->units.push_back(unitEngine);
    }

    template <typename TFunction, typename... Args>
        requires std::is_invocable_r_v<Task<>, TFunction, Args...>
    void launch(
        TFunction &&function,
        Args &&...args
    ) {
        _tasks.emplace_back(
            launch(_context, std::bind_front(std::forward<TFunction>(function), std::forward<Args>(args)...))
        );
    }

    template <typename TFunction, typename TReceiver, typename... Args>
        requires std::is_member_function_pointer_v<std::decay_t<TFunction>> &&
        std::is_invocable_r_v<Task<>, TFunction, TReceiver, Args...>
    void launch(
        TFunction &&function,
        TReceiver &&receiver,
        Args &&...args
    ) {
        _tasks.emplace_back(launch(
            _context,
            std::bind_front(
                std::forward<TFunction>(function), std::forward<TReceiver>(receiver), std::forward<Args>(args)...
            )
        ));
    }

  private:
    [[nodiscard]]
    Task<> launch(
        std::shared_ptr<ScopeContext> context,
        std::move_only_function<Task<>()> function
    );
};
}