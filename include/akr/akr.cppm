module;

#include "akr.hpp"

export module akr;

export namespace akr {
using akr::set_debug_fn;

using akr::use_default_debugger;

using akr::notify;

using akr::terminate;

using akr::fail;

using akr::error;

using akr::throw_logic;

using akr::throw_runtime;
}  // namespace akr