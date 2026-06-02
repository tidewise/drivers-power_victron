#include <boost/test/unit_test.hpp>
#include <power_victron/Dummy.hpp>

using namespace power_victron;

BOOST_AUTO_TEST_CASE(it_should_not_crash_when_welcome_is_called)
{
    power_victron::DummyClass dummy;
    dummy.welcome();
}
