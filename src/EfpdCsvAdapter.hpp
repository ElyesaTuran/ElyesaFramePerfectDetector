#pragma once

#include "ReplayData.hpp"
#include <charconv>
#include <sstream>

namespace fpd {

// EFPD's documented interchange CSV (not a third-party replay format):
// frame,player,kind,control,value,pressed,timestamp_us
// Quoted CSV fields are intentionally unsupported; values must be plain scalars.
class EfpdCsvAdapter final : public ReplayAdapter {
public:
    std::string_view id() const override { return "efpd-csv-v1"; }

    bool canRead(std::string_view filename, std::string_view data) const override {
        return filename.size() >= 9 &&
               filename.substr(filename.size() - 9) == ".efpd.csv" &&
               data.find("frame,player,kind,control,value,pressed,timestamp_us") == 0;
    }

    std::optional<ReplayDocument> decode(
        std::string_view filename, std::string_view data,
        std::string& error) const override {
        if (!canRead(filename, data)) {
            error = "Not an EFPD CSV v1 file.";
            return std::nullopt;
        }

        ReplayDocument replay;
        replay.metadata.sourceTool = "EFPD";
        replay.metadata.sourceFormat = std::string(id());

        std::istringstream input{std::string(data)};
        std::string line;
        std::getline(input, line); // header
        std::size_t lineNumber = 1;

        while (std::getline(input, line)) {
            ++lineNumber;
            if (line.empty()) continue;
            std::istringstream row(line);
            std::string fields[7];
            for (int i = 0; i < 7; ++i) {
                if (!std::getline(row, fields[i], ',')) {
                    error = "Expected 7 columns at line " + std::to_string(lineNumber);
                    return std::nullopt;
                }
            }
            std::string extra;
            if (std::getline(row, extra, ',')) {
                error = "Too many columns at line " + std::to_string(lineNumber);
                return std::nullopt;
            }

            ReplayEvent event;
            auto parseInt = [](const std::string& value, auto& out) {
                const auto* begin = value.data();
                const auto* end = begin + value.size();
                auto result = std::from_chars(begin, end, out);
                return result.ec == std::errc{} && result.ptr == end;
            };
            if (!parseInt(fields[0], event.frame) ||
                !parseInt(fields[1], event.player) ||
                !parseInt(fields[3], event.control)) {
                error = "Invalid integer at line " + std::to_string(lineNumber);
                return std::nullopt;
            }
            try {
                std::size_t used = 0;
                event.value = std::stod(fields[4], &used);
                if (used != fields[4].size()) throw std::invalid_argument("value");
            } catch (...) {
                error = "Invalid value at line " + std::to_string(lineNumber);
                return std::nullopt;
            }

            if (fields[2] == "button") event.kind = InputKind::Button;
            else if (fields[2] == "analog") event.kind = InputKind::Analog;
            else if (fields[2] == "unknown") event.kind = InputKind::Unknown;
            else {
                error = "Unknown input kind at line " + std::to_string(lineNumber);
                return std::nullopt;
            }

            if (fields[5] == "1" || fields[5] == "true") event.pressed = true;
            else if (fields[5] == "0" || fields[5] == "false") event.pressed = false;
            else {
                error = "Invalid pressed flag at line " + std::to_string(lineNumber);
                return std::nullopt;
            }

            if (fields[6] != "-") {
                std::int64_t timestamp = 0;
                if (!parseInt(fields[6], timestamp)) {
                    error = "Invalid timestamp at line " + std::to_string(lineNumber);
                    return std::nullopt;
                }
                event.timestampMicros = timestamp;
            }
            replay.events.push_back(event);
        }

        auto validation = validateReplay(replay);
        if (validation.status != ReplayValidationStatus::Valid) {
            error = validation.message;
            return std::nullopt;
        }
        return replay;
    }
};

} // namespace fpd
