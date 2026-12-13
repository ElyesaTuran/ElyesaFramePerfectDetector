#pragma once
#include <cmath>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace fpd {
struct FrameWindow {
    int firstFrame;
    int lastFrame;
    int widthFrames;
    double equivalentFPS;
};

enum class AnalysisStatus {
    Complete, NeedMoreSamples, ConflictingSamples,
    MultipleSuccessWindows, InvalidRefreshRate
};

struct Analysis {
    AnalysisStatus status;
    std::optional<FrameWindow> window;
    std::string message;
};

class WindowEstimator {
public:
    void addSample(int offset, bool success) {
        auto [it, inserted] = m_samples.emplace(offset, success);
        if (!inserted && it->second != success) m_conflict = true;
    }

    Analysis analyze(double refreshRate) const {
        if (!std::isfinite(refreshRate) || refreshRate <= 0.0)
            return {AnalysisStatus::InvalidRefreshRate, std::nullopt,
                    "Refresh rate must be positive and finite."};
        if (m_conflict)
            return {AnalysisStatus::ConflictingSamples, std::nullopt,
                    "An offset was recorded as both success and failure."};

        std::vector<int> successes;
        for (const auto& sample : m_samples)
            if (sample.second) successes.push_back(sample.first);

        if (successes.empty())
            return {AnalysisStatus::NeedMoreSamples, std::nullopt,
                    "No successful offsets recorded."};

        const int first = successes.front();
        const int last = successes.back();

        for (int frame = first; frame <= last; ++frame) {
            auto it = m_samples.find(frame);
            if (it == m_samples.end())
                return {AnalysisStatus::NeedMoreSamples, std::nullopt,
                        "Untested offsets remain inside the possible window."};
            if (!it->second)
                return {AnalysisStatus::MultipleSuccessWindows, std::nullopt,
                        "Successes are split into separate ranges."};
        }

        auto before = m_samples.find(first - 1);
        auto after = m_samples.find(last + 1);
        if (before == m_samples.end() || after == m_samples.end() ||
            before->second || after->second)
            return {AnalysisStatus::NeedMoreSamples, std::nullopt,
                    "Test one offset immediately before and after the range."};

        const int width = last - first + 1;
        return {AnalysisStatus::Complete,
                FrameWindow{first, last, width, refreshRate / width},
                "The success range is bounded by observed failures."};
    }

private:
    std::map<int, bool> m_samples;
    bool m_conflict = false;
};

inline std::optional<double> equivalentFPS(double refreshRate, double windowFrames) {
    if (!std::isfinite(refreshRate) || !std::isfinite(windowFrames) ||
        refreshRate <= 0.0 || windowFrames <= 0.0)
        return std::nullopt;
    return refreshRate / windowFrames;
}
} // namespace fpd
