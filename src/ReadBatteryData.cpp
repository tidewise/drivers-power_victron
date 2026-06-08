#include <chrono>
#include <iostream>
#include <power_victron/Driver.hpp>
#include <string>
#include <thread>

using namespace std;
using namespace power_victron;

void usage()
{
    cout << "Usage: power_victron_read_battery <ip> <port> <address>" << endl;
}

int main(int argc, char** argv)
{
    if (argc < 4) {
        usage();
        return 1;
    }

    string ip = argv[1];
    string port = argv[2];
    int address = stoi(argv[3]);

    Driver driver;
    driver.setAddress(address);
    try {
        driver.openURI("tcp://" + ip + ":" + port);
    }
    catch (const std::exception& e) {
        cerr << "Error opening connection: " << e.what() << endl;
        return 1;
    }

    while (true) {
        try {
            BatteryData data = driver.readBatteryData();
            cout << "\033[2J\033[H";
            cout << "--- Battery Data (Address 226) ---" << endl;
            cout << "alarms: " << data.alarms << endl;
            cout << "battery_power: " << data.battery_power << endl;
            cout << "battery_voltage: " << data.battery_voltage << endl;
            cout << "starter_battery_voltage: " << data.starter_battery_voltage << endl;
            cout << "current: " << data.current << endl;
            cout << "battery_temperature: " << data.battery_temperature.getCelsius()
                 << endl;
            cout << "mid_point_voltage: " << data.mid_point_voltage << endl;
            cout << "mid_point_deviation: " << data.mid_point_deviation << endl;
            cout << "consumed_amphours: " << data.consumed_amphours << endl;
            cout << "state_of_charge: " << data.state_of_charge << endl;
            cout << "relay_status: " << data.relay_status << endl;
            cout << "deepest_discharge: " << data.deepest_discharge << endl;
            cout << "last_discharge: " << data.last_discharge << endl;
            cout << "average_discharge: " << data.average_discharge << endl;
            cout << "charge_cycles: " << data.charge_cycles << endl;
            cout << "full_discharges: " << data.full_discharges << endl;
            cout << "total_ah_drawn: " << data.total_ah_drawn << endl;
            cout << "minimum_voltage: " << data.minimum_voltage << endl;
            cout << "maximum_voltage: " << data.maximum_voltage << endl;
            cout << "time_since_last_full_charge: "
                 << data.time_since_last_full_charge.toSeconds() << endl;
            cout << "automatic_syncs: " << data.automatic_syncs << endl;
            cout << "low_voltage_alarms: " << data.low_voltage_alarms << endl;
            cout << "high_voltage_alarms: " << data.high_voltage_alarms << endl;
            cout << "low_starter_voltage_alarms: " << data.low_starter_voltage_alarms
                 << endl;
            cout << "high_starter_voltage_alarms: " << data.high_starter_voltage_alarms
                 << endl;
            cout << "minimum_starter_voltage: " << data.minimum_starter_voltage << endl;
            cout << "maximum_starter_voltage: " << data.maximum_starter_voltage << endl;
            cout << "low_fused_voltage_alarms: " << data.low_fused_voltage_alarms << endl;
            cout << "high_fused_voltage_alarms: " << data.high_fused_voltage_alarms
                 << endl;
            cout << "minimum_fused_voltage: " << data.minimum_fused_voltage << endl;
            cout << "maximum_fused_voltage: " << data.maximum_fused_voltage << endl;
            cout << "discharged_energy: " << data.discharged_energy << endl;
            cout << "charged_energy: " << data.charged_energy << endl;
            cout << "time_to_go: " << data.time_to_go.toSeconds() << endl;
            cout << "state_of_health: " << data.state_of_health << endl;
            cout << "max_charge_voltage: " << data.max_charge_voltage << endl;
            cout << "min_discharge_voltage: " << data.min_discharge_voltage << endl;
            cout << "max_charge_current: " << data.max_charge_current << endl;
            cout << "max_discharge_current: " << data.max_discharge_current << endl;
            cout << "capacity: " << data.capacity << endl;
            cout << "diagnostics_errors: " << endl;
            for (size_t i = 0; i < data.diagnostics_errors.size(); ++i) {
                cout << "  [" << i
                     << "] Time: " << data.diagnostics_errors[i].time.toSeconds()
                     << " Error: " << static_cast<int>(data.diagnostics_errors[i].error)
                     << endl;
            }
            cout << "minimum_cell_temperature: "
                 << data.minimum_cell_temperature.getCelsius() << endl;
            cout << "maximum_cell_temperature: "
                 << data.maximum_cell_temperature.getCelsius() << endl;
            cout << "consumed_amphours_1: " << data.consumed_amphours_1 << endl;
            cout << "state: " << data.state << endl;
            cout << "error_code: " << static_cast<int>(data.error_code) << endl;
            cout << std::boolalpha;
            cout << "system_switch: " << data.system_switch << endl;
            cout << "balancing: " << data.balancing << endl;
            cout << std::noboolalpha;
            cout << "system_minimum_cell_voltage: " << data.system_minimum_cell_voltage
                 << endl;
            cout << "system_maximum_cell_voltage: " << data.system_maximum_cell_voltage
                 << endl;
            cout << "diagnostics_shutdowns_due_to_error: "
                  << data.diagnostics_shutdowns_due_to_error << endl;
            cout << "historical_min_cell_voltage: " << data.historical_min_cell_voltage << endl;
            cout << "historical_max_cell_voltage: " << data.historical_max_cell_voltage << endl;
            cout << "mode: " << static_cast<int>(data.mode) << endl;
            cout << "balancer_status: " << static_cast<int>(data.balancer_status) << endl;
            cout << "connection_information: " << data.connection_information << endl;
        }
        catch (const std::exception& e) {
            cerr << "Error during Modbus operation: " << e.what() << endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    return 0;
}
