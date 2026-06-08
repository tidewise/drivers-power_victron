rock_library(power_victron
    SOURCES Driver.cpp
    HEADERS Driver.hpp BatteryRegisters.hpp BatteryData.hpp
    DEPS_PKGCONFIG modbus)

rock_executable(power_victron_read_battery ReadBatteryData.cpp
    DEPS power_victron)
