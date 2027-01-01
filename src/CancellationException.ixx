export module cppism.stc:CancellationException;

import std;

namespace cppism::stc {
export class CancellationException : public std::exception {};
}