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

#pragma once

#include <expected>
#include <functional>
#include <memory>
#include <string>
#include <string_view>

namespace akr {
/**
 * @brief Set the debug function
 *
 * @param fn Debug function
 */
void set_debug_fn(std::function<void(std::string_view)> fn) noexcept;

/**
 * @brief Set the default debug function
 * @details When it`s called, you can debug message by standard error out
 *
 */
void use_default_debugger() noexcept;

/**
 * @brief Reset the debug functions
 *
 */
void reset_debugger() noexcept;

/**
 * @brief call debug function
 * @details If a custom debug function is set, call it. If no such function is set but a
 * default debug function is defined, the output is directed to standard error.
 *
 * @param msg Debug message
 * @throws If a custom debug function is set, may be thrown by that function
 */
void notify(const std::string_view msg);

/**
 * @brief Call debug function and then call std::terminate
 *
 * @param msg Debug message
 * @throws It is the same as the exception thrown by `notify`.
 */
[[noreturn]] void terminate(const std::string_view msg);

/**
 * @brief call debug function and return false
 *
 * @param msg Debug message
 * @throws It is the same as the exception thrown by `notify`
 * @return false
 */
[[nodiscard]] auto fail(const std::string_view msg) -> bool;

/**
 * @brief It is an error class. we expect that it`s used with std::expected.
 *
 */
class error final {
    class impl;

  public:
    /**
     * @brief Default copy constructor and operator=
     * @throw std::bad_alloc
     */
    error(const error&);
    auto operator=(const error&) -> error&;

    /**
     * @brief Default move constructor operator=
     *
     */
    error(error&&) noexcept;
    auto operator=(error&&) noexcept -> error&;

    /**
     * @brief Default destructor
     *
     */
    ~error() noexcept;

    /**
     * @brief Make logic error object
     *
     * @param msg Error message
     * @throw std::bad_alloc
     * @return std::unexpected<error>
     */
    [[nodiscard]] static auto throw_logic(const std::string_view msg) -> std::unexpected<error>;

    /**
     * @brief Make runtime error object
     *
     * @param msg Error message
     * @throw std::bad_alloc
     * @return std::unexpected<error>
     */

    [[nodiscard]] static auto throw_runtime(const std::string_view msg) -> std::unexpected<error>;

    /**
     * @brief Get error messages
     *
     * @throw std::bad_alloc
     * @return std::string Error messages
     */
    [[nodiscard]] auto what() const -> std::string;

    /**
     * @brief standard error out messages and then call std::terminate
     *
     * @throw std::bad_alloc
     */
    [[noreturn]] void panic() const;

    /**
     * @brief Transmit error as logic
     *
     * @param msg Error message
     * @throw std::bad_alloc
     * @return std::unexpected<error>
     */
    [[nodiscard]] auto rethrow_logic(const std::string_view msg) const -> std::unexpected<error>;

    /**
     * @brief Transmit error as runtime
     *
     * @param msg Error message
     * @throw std::bad_alloc
     * @return std::unexpected<error>
     */

    [[nodiscard]] auto rethrow_runtime(const std::string_view msg) const -> std::unexpected<error>;

  private:
    explicit error(std::indirect<error::impl> impl) noexcept;

    std::indirect<error::impl> impl_;
};

/**
 * @brief alias of error::throw_logic
 */
[[nodiscard]] auto throw_logic(const std::string_view msg) -> std::unexpected<error>;

/**
 * @brief alias of error::throw_runtime
 */
[[nodiscard]] auto throw_runtime(const std::string_view msg) -> std::unexpected<error>;
}  // namespace akr