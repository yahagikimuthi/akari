// This file is part of akari.

// Copyright © 2026 yahagikimuthi

// akari is free software: you can redistribute it and/or modify it under the terms of the GNU
// General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// akari is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details.

// You should have received a copy of the GNU General Public License along with akari. If not, see
// <https://www.gnu.org/licenses/>.

// This file is part of akari.

// Copyright © 2026 yahagikimuthi

// akari is free software: you can redistribute it and/or modify it under the terms of the GNU
// General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// akari is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details.

// You should have received a copy of the GNU General Public License along with akari. If not, see
// <https://www.gnu.org/licenses/>.

#include "akr/akr.hpp"

#include <cstdint>
#include <cstdio>
#include <exception>
#include <expected>
#include <functional>
#include <memory>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {
class debugger final {
  public:
    template <typename... Args>
    debugger(Args&&...) noexcept = delete;

    static void set(std::function<void(std::string_view)>&& fn) noexcept { fn_ = std::move(fn); }

    static void set_default() noexcept { is_default_ = true; }

    static void reset() noexcept {
        fn_         = {};
        is_default_ = false;
    }

    static void notify(const std::string_view msg) {
        if (fn_) {
            fn_(msg);
        } else if (is_default_) {
            std::println(stderr, "{}", msg);
        }
    }

  private:
    static inline auto           fn_         = std::function<void(std::string_view)>{};  // NOLINT
    static inline constinit auto is_default_ = false;
};

enum class error_category : std::uint8_t { runtime, logic };

struct error_code final {
    error_category category;
    std::string    msg;
};
}  // namespace

namespace akr {
void set_debug_fn(std::function<void(std::string_view)> fn) noexcept {
    debugger::set(std::move(fn));
}

void use_default_debugger() noexcept {
    debugger::set_default();
}

void reset_debugger() noexcept {
    debugger::reset();
}

void notify(const std::string_view msg) {
    debugger::notify(msg);
}

[[noreturn]] void terminate(const std::string_view msg) {
    notify(msg);
    std::terminate();
}

[[nodiscard]] auto fail(const std::string_view msg) -> bool {
    notify(msg);
    return false;
}

class error::impl {
  public:
    impl(const error_category category, const std::string_view msg) {
        codes_.emplace_back(category, std::string{msg});
    }

    [[nodiscard]] auto what() const -> std::string {
        auto out = std::string{};
        for (const auto& [i, code] : std::views::enumerate(codes_)) {
            if (i != 0) out += "-> ";

            if (code.category == error_category::logic)
                out += "[Logic Error]: ";
            else if (code.category == error_category::runtime)
                out += "[Runtime Error]: ";

            out += code.msg;
            out += '\n';
        }

        return out;
    }

    [[noreturn]] void panic() const {
        std::println(stderr, "{}", what());
        std::terminate();
    }

    [[nodiscard]] auto rethrow(const error_category category, const std::string_view msg) const
        -> error::impl {
        auto out = std::vector<error_code>{};
        out.emplace_back(category, std::string{msg});
        out.append_range(codes_);
        return error::impl{std::move(out)};
    }

  private:
    explicit impl(std::vector<error_code>&& codes) noexcept : codes_{std::move(codes)} {}

    std::vector<error_code> codes_;
};

error::error(std::indirect<error::impl> impl) noexcept : impl_{std::move(impl)} {}

error::error(const error&)                        = default;
auto error::operator=(const error&) -> error&     = default;
error::error(error&&) noexcept                    = default;
auto error::operator=(error&&) noexcept -> error& = default;
error::~error() noexcept                          = default;

[[nodiscard]] auto error::throw_logic(const std::string_view msg) -> std::unexpected<error> {
    return std::unexpected{error{std::indirect{impl{error_category::logic, msg}}}};
}

[[nodiscard]] auto error::throw_runtime(const std::string_view msg) -> std::unexpected<error> {
    return std::unexpected{error{std::indirect{impl{error_category::runtime, msg}}}};
}

[[nodiscard]] auto error::what() const -> std::string {
    return impl_->what();
}

[[noreturn]] void error::panic() const {
    impl_->panic();
}

[[nodiscard]] auto error::rethrow_logic(const std::string_view msg
) const -> std::unexpected<error> {
    return std::unexpected{error{std::indirect{impl_->rethrow(error_category::logic, msg)}}};
}

[[nodiscard]] auto error::rethrow_runtime(const std::string_view msg
) const -> std::unexpected<error> {
    return std::unexpected{error{std::indirect{impl_->rethrow(error_category::runtime, msg)}}};
}

[[nodiscard]] auto throw_logic(const std::string_view msg) -> std::unexpected<error> {
    return error::throw_logic(msg);
}

[[nodiscard]] auto throw_runtime(const std::string_view msg) -> std::unexpected<error> {
    return error::throw_runtime(msg);
}
}  // namespace akr