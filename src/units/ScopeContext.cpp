module cppism.stc;

namespace cppism::stc::units {
ScopeContext::ScopeContext() :
    units() {
}

std::shared_ptr<ScopeContext> ScopeContext::getTlInstance() {
    return instance;
}

void ScopeContext::setTlInstance(std::shared_ptr<ScopeContext> value) {
    instance.swap(value);
}
}