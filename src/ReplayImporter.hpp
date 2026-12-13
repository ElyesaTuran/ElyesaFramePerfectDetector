#pragma once

#include "EfpdCsvAdapter.hpp"
#include "ReplayData.hpp"
#include <memory>
#include <string>
#include <string_view>

namespace fpd {

struct ReplayImportResult {
    std::optional<ReplayDocument> replay;
    std::string adapterId;
    std::string error;

    explicit operator bool() const { return replay.has_value(); }
};

class ReplayImporter {
public:
    ReplayImporter() {
        m_registry.add(std::make_shared<EfpdCsvAdapter>());
    }

    ReplayImportResult import(std::string_view filename,
                              std::string_view data) const {
        const auto* adapter = m_registry.find(filename, data);
        if (!adapter) {
            return {std::nullopt, {},
                    "No installed adapter recognizes this replay file."};
        }

        std::string error;
        auto replay = adapter->decode(filename, data, error);
        if (!replay) return {std::nullopt, std::string(adapter->id()), error};

        return {std::move(replay), std::string(adapter->id()), {}};
    }

    std::size_t adapterCount() const { return m_registry.size(); }

private:
    ReplayAdapterRegistry m_registry;
};

} // namespace fpd
