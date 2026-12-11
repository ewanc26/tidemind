#ifndef TIDEMIND_SUPPORT_HPP
#define TIDEMIND_SUPPORT_HPP

#include <filesystem>
#include <optional>
#include <string>

namespace tide::support {

// An occasional, non-blocking support hint shown as a toast at startup. Shown
// no sooner than two weeks after the first launch and at most once every 180
// days. `--no-support-notice` opts out for good. Never shown in smoke-test or
// screenshot runs.

struct State {
    std::optional<long long> firstSeenMs;
    std::optional<long long> lastShownMs;
    bool optedOut = false;
};

constexpr long long kFirstLaunchDelayMs = 14LL * 24 * 60 * 60 * 1000;
constexpr long long kShowIntervalMs = 180LL * 24 * 60 * 60 * 1000;

bool isDue(const State &state, long long nowMs);
State parse(const std::string &text);
std::string serialise(const State &state);

// $XDG_DATA_HOME/tidemind/support-notice, falling back to ~/.local/share.
std::filesystem::path defaultPath();

// Loads the state, records the first launch, returns true when the hint is due
// (and records it as shown). Saves the state either way.
bool checkAndRecord(const std::filesystem::path &path, long long nowMs, bool optOutNow);

} // namespace tide::support

#endif
