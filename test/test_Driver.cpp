#include "Helpers.hpp"
#include <gtest/gtest.h>
#include <iodrivers_base/FixtureGTest.hpp>
#include <power_victron/Driver.hpp>

using namespace power_victron;

struct DriverTest : public testing::Test,
                    public iodrivers_base::Fixture<Driver>,
                    public Helpers<DriverTest> {
    DriverTest()
        : Helpers<DriverTest>(*this)
    {
    }
};

TEST_F(DriverTest, it_reads_battery_data)
{
    IODRIVERS_BASE_MOCK();
    driver.setAddress(12);

    EXPECT_MODBUS_READ(12, true, BatteryRegisters::LOW_VOLTAGE_ALARM, {0});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::HIGH_VOLTAGE_ALARM, {2});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::LOW_STARTER_VOLTAGE_ALARM, {0});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::HIGH_STARTER_VOLTAGE_ALARM, {2});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::LOW_STATE_OF_CHARGE_ALARM, {0});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::LOW_TEMPERATURE_ALARM, {2});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::HIGH_TEMPERATURE_ALARM, {0});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::MID_VOLTAGE_ALARM, {2});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::LOW_FUSED_VOLTAGE_ALARM, {0});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::HIGH_FUSED_VOLTAGE_ALARM, {2});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::FUSE_BLOWN_ALARM, {0});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::HIGH_INTERNAL_TEMPERATURE_ALARM, {2});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::HIGH_CHARGE_CURRENT_ALARM, {0});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::HIGH_DISCHARGE_CURRENT_ALARM, {2});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::CELL_IMBALANCE_ALARM, {0});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::INTERNAL_FAILURE_ALARM, {2});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::HIGH_CHARGE_TEMPERATURE_ALARM, {0});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::LOW_CHARGE_TEMPERATURE_ALARM, {2});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::LOW_CELL_VOLTAGE_ALARM, {0});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::BMS_CABLE_ALARM, {2});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::BMS_CONTACTOR_RESISTANCE_ALARM, {0});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::BMS_HIGH_CURRENT_ALARM, {2});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::BATTERY_POWER, {0, 23});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::BATTERY_VOLTAGE, {24});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::STARTER_BATTERY_VOLTAGE, {25});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::CURRENT, {26});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::BATTERY_TEMPERATURE, {27});
    EXPECT_MODBUS_READ(12,
        true,
        BatteryRegisters::MID_POINT_VOLTAGE_OF_THE_BATTERY_BANK,
        {28});
    EXPECT_MODBUS_READ(12,
        true,
        BatteryRegisters::MID_POINT_DEVIATION_OF_THE_BATTERY_BANK,
        {29});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::CONSUMED_AMPHOURS, {30});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::STATE_OF_CHARGE, {31});
    EXPECT_MODBUS_READ(12, false, BatteryRegisters::RELAY_STATUS, {32});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::DEEPEST_DISCHARGE, {33});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::LAST_DISCHARGE, {34});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::AVERAGE_DISCHARGE, {35});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::CHARGE_CYCLES, {36});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::FULL_DISCHARGES, {37});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::TOTAL_AH_DRAWN, {38});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::MINIMUM_VOLTAGE, {39});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::MAXIMUM_VOLTAGE, {40});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::TIME_SINCE_LAST_FULL_CHARGE, {41});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::AUTOMATIC_SYNCS, {42});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::LOW_VOLTAGE_ALARMS, {43});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::HIGH_VOLTAGE_ALARMS, {44});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::LOW_STARTER_VOLTAGE_ALARMS, {45});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::HIGH_STARTER_VOLTAGE_ALARMS, {46});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::MINIMUM_STARTER_VOLTAGE, {47});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::MAXIMUM_STARTER_VOLTAGE, {48});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::LOW_FUSED_VOLTAGE_ALARMS, {49});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::HIGH_FUSED_VOLTAGE_ALARMS, {50});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::MINIMUM_FUSED_VOLTAGE, {51});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::MAXIMUM_FUSED_VOLTAGE, {52});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::DISCHARGED_ENERGY, {53});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::CHARGED_ENERGY, {54});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::TIME_TO_GO, {55});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::STATE_OF_HEALTH, {56});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::MAX_CHARGE_VOLTAGE, {57});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::MIN_DISCHARGE_VOLTAGE, {58});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::MAX_CHARGE_CURRENT, {59});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::MAX_DISCHARGE_CURRENT, {60});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::CAPACITY, {61});
    EXPECT_MODBUS_READ(12,
        true,
        BatteryRegisters::DIAGNOSTICS_1ST_LAST_ERROR_TIMESTAMP,
        {0, 62});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::DIAGNOSTICS_1ST_LAST_ERROR, {63});
    EXPECT_MODBUS_READ(12,
        true,
        BatteryRegisters::DIAGNOSTICS_2ND_LAST_ERROR_TIMESTAMP,
        {0, 64});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::DIAGNOSTICS_2ND_LAST_ERROR, {65});
    EXPECT_MODBUS_READ(12,
        true,
        BatteryRegisters::DIAGNOSTICS_3RD_LAST_ERROR_TIMESTAMP,
        {0, 66});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::DIAGNOSTICS_3RD_LAST_ERROR, {67});
    EXPECT_MODBUS_READ(12,
        true,
        BatteryRegisters::DIAGNOSTICS_4TH_LAST_ERROR_TIMESTAMP,
        {0, 68});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::DIAGNOSTICS_4TH_LAST_ERROR, {69});

    EXPECT_MODBUS_READ(12, true, BatteryRegisters::MINIMUM_CELL_TEMPERATURE, {70});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::MAXIMUM_CELL_TEMPERATURE, {71});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::CONSUMED_AMPHOURS_2, {0, 72});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::STATE, {73});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::ERROR, {74});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::SYSTEM_SWITCH, {75});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::BALANCING, {76});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::SYSTEM_MINIMUM_CELL_VOLTAGE, {77});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::SYSTEM_MAXIMUM_CELL_VOLTAGE, {78});
    EXPECT_MODBUS_READ(12,
        true,
        BatteryRegisters::DIAGNOSTICS_SHUTDOWNS_DUE_TO_ERROR,
        {79});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::HISTORY_MIN_CELL_VOLTAGE, {80});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::HISTORY_MAX_CELL_VOLTAGE, {81});
    EXPECT_MODBUS_READ(12, false, BatteryRegisters::MODE, {82});
    EXPECT_MODBUS_READ(12, true, BatteryRegisters::BALANCER_STATUS, {83});

    BatteryData data = driver.readBatteryData();

    ASSERT_EQ(23, data.battery_power);
    ASSERT_NEAR(0.24, data.battery_voltage, 1e-3);
    ASSERT_NEAR(0.25, data.starter_battery_voltage, 1e-3);
    ASSERT_NEAR(2.6, data.current, 1e-3);
    ASSERT_NEAR(2.7, data.battery_temperature.getCelsius(), 1e-3);
    ASSERT_NEAR(0.28, data.mid_point_voltage, 1e-3);
    ASSERT_NEAR(0.29, data.mid_point_deviation, 1e-3);
    ASSERT_NEAR(300.0, data.consumed_amphours, 1e-3);
    ASSERT_NEAR(3.1, data.state_of_charge, 1e-3);
    ASSERT_EQ(32, data.relay_status);
    ASSERT_NEAR(330.0, data.deepest_discharge, 1e-3);
    ASSERT_NEAR(340.0, data.last_discharge, 1e-3);
    ASSERT_NEAR(350.0, data.average_discharge, 1e-3);
    ASSERT_EQ(36, data.charge_cycles);
    ASSERT_EQ(37, data.full_discharges);
    ASSERT_NEAR(380.0, data.total_ah_drawn, 1e-3);
    ASSERT_NEAR(0.39, data.minimum_voltage, 1e-3);
    ASSERT_NEAR(0.40, data.maximum_voltage, 1e-3);
    ASSERT_NEAR(4100.0, data.time_since_last_full_charge.toSeconds(), 1e-3);
    ASSERT_EQ(42, data.automatic_syncs);
    ASSERT_EQ(43, data.low_voltage_alarms);
    ASSERT_EQ(44, data.high_voltage_alarms);
    ASSERT_EQ(45, data.low_starter_voltage_alarms);
    ASSERT_EQ(46, data.high_starter_voltage_alarms);
    ASSERT_NEAR(0.47, data.minimum_starter_voltage, 1e-3);
    ASSERT_NEAR(0.48, data.maximum_starter_voltage, 1e-3);
    ASSERT_EQ(49, data.low_fused_voltage_alarms);
    ASSERT_EQ(50, data.high_fused_voltage_alarms);
    ASSERT_NEAR(0.51, data.minimum_fused_voltage, 1e-3);
    ASSERT_NEAR(0.52, data.maximum_fused_voltage, 1e-3);
    ASSERT_NEAR(5.3, data.discharged_energy, 1e-3);
    ASSERT_NEAR(5.4, data.charged_energy, 1e-3);
    ASSERT_NEAR(5500.0, data.time_to_go.toSeconds(), 1e-3);
    ASSERT_NEAR(5.6, data.state_of_health, 1e-3);
    ASSERT_NEAR(5.7, data.max_charge_voltage, 1e-3);
    ASSERT_NEAR(5.8, data.min_discharge_voltage, 1e-3);
    ASSERT_NEAR(5.9, data.max_charge_current, 1e-3);
    ASSERT_NEAR(6.0, data.max_discharge_current, 1e-3);
    ASSERT_NEAR(6.1, data.capacity, 1e-3);

    ASSERT_EQ(base::Time::fromSeconds(62), data.diagnostics_errors[0].time);
    ASSERT_EQ(static_cast<BatteryData::DiagnosticError>(63),
        data.diagnostics_errors[0].error);
    ASSERT_EQ(base::Time::fromSeconds(64), data.diagnostics_errors[1].time);
    ASSERT_EQ(static_cast<BatteryData::DiagnosticError>(65),
        data.diagnostics_errors[1].error);
    ASSERT_EQ(base::Time::fromSeconds(66), data.diagnostics_errors[2].time);
    ASSERT_EQ(static_cast<BatteryData::DiagnosticError>(67),
        data.diagnostics_errors[2].error);
    ASSERT_EQ(base::Time::fromSeconds(68), data.diagnostics_errors[3].time);
    ASSERT_EQ(static_cast<BatteryData::DiagnosticError>(69),
        data.diagnostics_errors[3].error);

    ASSERT_NEAR(7.0, data.minimum_cell_temperature.getCelsius(), 1e-3);
    ASSERT_NEAR(7.1, data.maximum_cell_temperature.getCelsius(), 1e-3);
    ASSERT_NEAR(72.0, data.consumed_amphours_1, 1e-3);
    ASSERT_EQ(static_cast<BatteryData::State>(73), data.state);
    ASSERT_EQ(static_cast<BatteryData::DiagnosticError>(74), data.error_code);
    ASSERT_EQ(75 == 1, data.system_switch);
    ASSERT_EQ(76 == 1, data.balancing);
    ASSERT_NEAR(0.77, data.system_minimum_cell_voltage, 1e-3);
    ASSERT_NEAR(0.78, data.system_maximum_cell_voltage, 1e-3);
    ASSERT_EQ(79, data.diagnostics_shutdowns_due_to_error);
    ASSERT_NEAR(0.80, data.historical_min_cell_voltage, 1e-3);
    ASSERT_NEAR(0.81, data.historical_max_cell_voltage, 1e-3);
    ASSERT_EQ(static_cast<BatteryData::Mode>(82), data.mode);
    ASSERT_EQ(static_cast<BatteryData::BalancerStatus>(83), data.balancer_status);
}
