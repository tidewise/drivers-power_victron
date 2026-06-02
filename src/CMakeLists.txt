rock_library(power_victron
    SOURCES Dummy.cpp
    HEADERS Dummy.hpp)

rock_executable(power_victron_bin Main.cpp
    DEPS power_victron)

