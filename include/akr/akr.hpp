// This file is part of akari.

// Copyright © 2026 yahagikimuthi

// akari is free software: you can redistribute it and/or modify it under the terms of the GNU
// General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// akari is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details.

// You should have received a copy of the GNU General Public License along with akari; see the file
// COPYING. If not, see <https://www.gnu.org/licenses/>.

#pragma once

#include <expected>
#include <functional>
#include <string>
#include <string_view>
#include <utility>
#include <exception>

#include "akr/detail/detail.hpp"

namespace akr {
inline void set_debug_fn(std::function<void(std::string_view)> fn) noexcept {
    detail::debugger::set(std::move(fn));
}

inline void use_default_debugger() noexcept {
    detail::debugger::set_default();
}

inline void notify(const std::string_view msg) noexcept {
    detail::debugger::notify(msg);
}

[[noreturn]] inline void terminate(const std::string_view msg) noexcept {
    notify(msg);
    std::terminate();
}

[[nodiscard]] inline auto fail(const std::string_view msg) noexcept -> bool {
    notify(msg);
    return false;
}

class error final {
  public:
    [[nodiscard]] static auto throw_logic(const std::string_view msg
    ) noexcept -> std::unexpected<error> {
        return std::unexpected{error{detail::error_category::logic, msg}};
    }

    [[nodiscard]] static auto throw_runtime(const std::string_view msg
    ) noexcept -> std::unexpected<error> {
        return std::unexpected{error{detail::error_category::runtime, msg}};
    }

    [[nodiscard]] auto what() const noexcept -> std::string { return impl_.what(); }

    [[noreturn]] void panic() const noexcept { impl_.panic(); }

    [[nodiscard]] auto rethrow_logic(const std::string_view msg
    ) const noexcept -> std::unexpected<error> {
        return rethrow(detail::error_category::logic, msg);
    }

    [[nodiscard]] auto rethrow_runtime(const std::string_view msg
    ) const noexcept -> std::unexpected<error> {
        return rethrow(detail::error_category::runtime, msg);
    }

  private:
    error(const detail::error_category category, const std::string_view msg) noexcept
        : impl_{category, msg} {}

    error(detail::error_impl&& impl) noexcept : impl_{std::move(impl)} {}

    [[nodiscard]] auto rethrow(const detail::error_category category, const std::string_view msg)
        const noexcept -> std::unexpected<error> {
        return std::unexpected{error{impl_.rethrow(category, msg)}};
    }

    detail::error_impl impl_;
};

[[nodiscard]] inline auto throw_logic(const std::string_view msg
) noexcept -> std::unexpected<error> {
    return error::throw_logic(msg);
}

[[nodiscard]] inline auto throw_runtime(const std::string_view msg
) noexcept -> std::unexpected<error> {
    return error::throw_runtime(msg);
}
}  // namespace akr