#include "../src/EfpdCsvAdapter.hpp"
#include <cassert>
#include <iostream>

int main() {
    fpd::EfpdCsvAdapter adapter;
    const std::string csv =
        "frame,player,kind,control,value,pressed,timestamp_us\n"
        "0,1,button,1,1,1,0\n"
        "1,1,button,1,0,0,4167\n";
    assert(adapter.canRead("test.efpd.csv", csv));
    std::string error;
    auto replay = adapter.decode("test.efpd.csv", csv, error);
    assert(replay.has_value());
    assert(replay->events.size() == 2);
    assert(replay->events[1].frame == 1);
    assert(!replay->events[1].pressed);

    const std::string bad =
        "frame,player,kind,control,value,pressed,timestamp_us\n"
        "x,1,button,1,1,1,0\n";
    assert(!adapter.decode("bad.efpd.csv", bad, error));
    std::cout << "All EFPD CSV adapter tests passed.\n";
}
