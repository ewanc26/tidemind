#include "support.hpp"

#include <cstdio>
#include <filesystem>
#include <fstream>

using namespace tide::support;

namespace {
constexpr long long kDay = 24LL * 60 * 60 * 1000;
constexpr long long kT0 = 1'000'000'000'000LL;
int failures = 0;

void check(bool ok, const char *what) {
    std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++failures;
}
} // namespace

int main() {
    State s;
    check(!isDue(s, kT0 + 1000 * kDay), "no hint before a first launch is recorded");
    s.firstSeenMs = kT0;
    check(!isDue(s, kT0 + 13 * kDay), "no hint in the first two weeks");
    check(isDue(s, kT0 + 14 * kDay), "a hint after two weeks");
    s.lastShownMs = kT0 + 14 * kDay;
    check(!isDue(s, kT0 + 14 * kDay + 179 * kDay), "at most once every 180 days");
    check(isDue(s, kT0 + 14 * kDay + 180 * kDay), "again after 180 days");
    s.optedOut = true;
    check(!isDue(s, kT0 + 1000 * kDay), "the opt-out is permanent");

    State round = parse(serialise(s));
    check(round.firstSeenMs == s.firstSeenMs && round.lastShownMs == s.lastShownMs && round.optedOut,
          "state round-trips through its file format");
    State damaged = parse("first_seen_ms=x\nlast_shown_ms=-1\nopted_out=yes\n");
    check(!damaged.firstSeenMs && !damaged.lastShownMs && !damaged.optedOut, "damaged lines are ignored");

    auto dir = std::filesystem::temp_directory_path() / "tidemind-support-test";
    std::filesystem::remove_all(dir);
    auto path = dir / "support-notice";
    check(!checkAndRecord(path, kT0, false), "first launch records the date but shows nothing");
    check(!checkAndRecord(path, kT0 + 13 * kDay, false), "still nothing at day 13");
    check(checkAndRecord(path, kT0 + 14 * kDay, false), "due at day 14, and recorded as shown");
    check(!checkAndRecord(path, kT0 + 15 * kDay, false), "not again the next day");
    check(!checkAndRecord(path, kT0 + 400 * kDay, true), "passing --no-support-notice opts out for good");
    check(!checkAndRecord(path, kT0 + 900 * kDay, false), "and stays opted out on later launches");
    std::filesystem::remove_all(dir);

    if (failures) std::printf("%d failure(s)\n", failures);
    return failures ? 1 : 0;
}
