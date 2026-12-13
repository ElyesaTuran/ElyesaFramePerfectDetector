#include "../src/ReplayImporter.hpp"
#include <cassert>
#include <iostream>

int main() {
    fpd::ReplayImporter importer;
    assert(importer.adapterCount() == 1);

    const std::string csv =
        "frame,player,kind,control,value,pressed,timestamp_us\n"
        "0,1,button,1,1,1,0\n"
        "1,1,button,1,0,0,4167\n";
    auto imported = importer.import("session.efpd.csv", csv);
    assert(imported);
    assert(imported.adapterId == "efpd-csv-v1");
    assert(imported.replay->events.size() == 2);

    auto unsupported = importer.import("session.xdbot", "not a known format");
    assert(!unsupported);
    assert(unsupported.error.find("No installed adapter") != std::string::npos);

    std::cout << "All replay importer tests passed.\n";
}
