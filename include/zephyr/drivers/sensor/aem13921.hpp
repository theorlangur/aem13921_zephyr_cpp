#ifndef AEM13921_PUBLIC_H_
#define AEM13921_PUBLIC_H_
#include <cstdint>
#include <variant>
#include <expected>
#include <zephyr/device.h>


namespace epeas{
    /**********************************************************************/
    /* Types and enums                                                    */
    /**********************************************************************/

    enum class src_t
    {
        _1 = 0,
        _2 = 1
    };

    enum class src_reg_mode_t: uint8_t
    {
        ConstantVoltage = 0,
        MPPT = 1
    };

    enum class mppt_ratio_t: uint8_t
    {
        _35       = 0,
        _50       = 1,
        _65       = 2,
        _70       = 3,
        _75       = 4,
        _80       = 5,
        _85       = 6,
        _ZMPP_100 = 7,
    };

    enum class mppt_wait_t: uint8_t
    {
        _1_8 = 0, //1.8ms
        _3_6 = 1, //3.6ms 
        _7_3 = 2, //7.3ms 
        _15  = 3, //15ms 
        _29  = 4, //29ms 
        _116 = 5, //116ms 
        _233 = 6, //223ms 
        _465 = 7, //465ms 
    };

    enum class mppt_period_t: uint8_t
    {
        _116   = 0, //116ms
        _233   = 1, //233ms
        _465   = 2, //465ms
        _931   = 3, //931ms
        _1862  = 4, //1862ms
        _3724  = 5, //3724ms
        _7447  = 6, //7447ms
        _14895 = 7, //14895ms
    };

    enum class scr_low_threshold_t: uint8_t
    {
        _113  = 0, //113mv
        _203  = 1, //203mv
        _255  = 2, //255mv
        _300  = 3, //300mv
        _360  = 4, //360mv
        _405  = 5, //405mv
        _510  = 6, //510mv
        _600  = 7, //600mv
    };

    enum class tmult_t: uint8_t
    {
        x1,
        x2,
        x3,
        x4,
        x6,
        x8,
        x12,
        x16,
    };

    enum class vload_t: uint8_t
    {
       off   = 0, 
       _0_6V = 1,
       _0_9V = 2,
       _1_2V = 3,
       _1_5V = 4,
       _1_8V = 5,
       _2_2V = 6,
       _2_5V = 7,
       _2_8V = 8,
       _3_0V = 9,
       _3_3V = 10,
       off1  = 11,
       off2  = 12,
       off3  = 13,
       off4  = 14,
       off5  = 15,
    };

    struct src_mppt_cfg_t
    {
        mppt_ratio_t  ratio;
        mppt_wait_t   wait;
        mppt_period_t period;
    };

    struct src_const_voltage_t
    {
        float v;
        uint8_t raw;
    };

    union src_low_threshold_reg_t
    {
        struct{
            scr_low_threshold_t src1threshold : 3;
            scr_low_threshold_t src2threshold : 3;
            uint8_t             reserved      : 2;
        }bits;
        uint8_t byte = {};
    };

    union boost_cfg_t
    {
        struct{
            uint8_t enabled    : 1 = 1;
            uint8_t high_power : 1 = 1;
            tmult_t mult       : 3 = tmult_t::x2;
            uint8_t reserved   : 3 = {};
        }bits = {};
        uint8_t byte;
    };

    union buck_cfg_t
    {
        struct{
            vload_t vload       : 4 = vload_t::off;
            tmult_t tmult       : 3 = tmult_t::x4;
            uint8_t reserved    : 1 = {};
        }bits = {};
        uint8_t byte;
    };

    union voltage5v_t
    {
        constexpr voltage5v_t() = default;
        voltage5v_t(uint8_t raw);
        voltage5v_t(float v);

        float get_voltage() const;
        void set_voltage(float v);

        struct{
            uint8_t enabled      : 1 = 1;
            uint8_t enabled_cv   : 1 = {};//constant voltage mode
            uint8_t threshold    : 5 = {};
            uint8_t reserved     : 1 = {};
        }bits = {};
        uint8_t byte;
    };

    using error_t = int;
    using src_regulation_t = std::variant<src_const_voltage_t, src_mppt_cfg_t>;

    enum class apm_window_t: uint8_t
    {
        _233ms = 0,
        _116ms = 1
    };

    enum class apm_mode_t: uint8_t
    {
        Counter = 0,
        PowerMeter = 1
    };

    union apm_cfg_t
    {
        struct{
            uint8_t     src1 : 1 = {};
            uint8_t     src2 : 1 = {};
            uint8_t     buck : 1 = {};
            uint8_t     ch5v : 1 = {};
            apm_mode_t  mode : 1 = {};
            apm_window_t win : 1 = {};
            uint8_t reserved : 2 = {};
        }bits = {};
        uint8_t byte;
    };

    struct irq_event_t{
        union reg_t
        {
            struct{
                //byte 0
                uint8_t     i2c_ready             : 1 = 1;
                uint8_t     v_ovdis_cross         : 1 = 0;
                uint8_t     v_charge_ready        : 1 = 0;
                uint8_t     v_overcharge          : 1 = 0;
                uint8_t     src_low               : 1 = 0;
                uint8_t     charge_temperature    : 1 = 0;
                uint8_t     discharge_temperature : 1 = 0;
                uint8_t     charger_5v_connected  : 1 = 0;

                //byte 1
                uint8_t     src1_mppt_start          : 1 = 0;
                uint8_t     src1_mppt_done           : 1 = 0;
                uint8_t     src2_mppt_start          : 1 = 0;
                uint8_t     src2_mppt_done           : 1 = 0;
                uint8_t     storage_voltage_measured : 1 = 0;
                uint8_t     temperature_measured     : 1 = 0;
                uint8_t     apm_done                 : 1 = 0;
                uint8_t     apm_error                : 1 = 0;
            }bits;
            uint8_t bytes[2] = {0,0};
        }reg;
        reg_t changed_bytes = {};

        void set_i2c_ready(bool v);
        void set_v_overdischarge(bool v);
        void set_v_charge_ready(bool v);
        void set_v_overcharge(bool v);
        void set_src_low(bool v);
        void set_charge_temperature(bool v);
        void set_discharge_temperature(bool v);
        void set_charge_5v_connected(bool v);

        void set_src1_mppt_start(bool v);
        void set_src1_mppt_done(bool v);
        void set_src2_mppt_start(bool v);
        void set_src2_mppt_done(bool v);
        void set_storage_voltage_measured(bool v);
        void set_temperature_measured(bool v);
        void set_apm_done(bool v);
        void set_apm_error(bool v);

        void mark_all_changed();
    };

    union status_t
    {
        struct{
            //byte 0
            uint8_t     ovdischarge          : 1 = 0;
            uint8_t     charge_ready         : 1 = 0;
            uint8_t     overcharge           : 1 = 0;
            uint8_t     src1_low             : 1 = 0;
            uint8_t     src2_low             : 1 = 0;
            uint8_t     charger_5v_connected : 1 = 0;
            uint8_t     reserved0            : 2 = 0;

            //byte 1
            uint8_t     temp_cold_charge     : 1 = 0;
            uint8_t     temp_hot_charge      : 1 = 0;
            uint8_t     temp_cold_dis        : 1 = 0;
            uint8_t     temp_hot_discharge   : 1 = 0;
            uint8_t     reserved1            : 4 = 0;
        }bits;
        uint8_t bytes[2] = {0,0};
    };

    union apm_counter_no_acc_t
    {
        struct{
            uint32_t counter  : 23;
            uint32_t reserved : 9;
        }value;
        uint32_t dw = 0;
        uint8_t bytes[4];
    };

    union apm_counter_acc_t
    {
        struct{
            uint32_t counter  : 19;
            uint32_t offset   : 5;
            uint32_t reserved : 8;
        }value;
        uint32_t dw = 0;
        uint8_t bytes[4];

        uint64_t get_value() const { return uint64_t(value.counter) << value.offset; }
    };

    union apm_power_meter_acc_t
    {
        struct{
            uint32_t power    : 19;
            uint32_t offset   : 5;
            uint32_t reserved : 8;
        }value;
        uint32_t dw = 0;
        uint8_t bytes[4];

        uint64_t get_value() const { return uint64_t(value.power) << value.offset; }
    };

    union apm_charge_5v_t
    {
        uint16_t value = 0;
        uint8_t bytes[2];
    };

    using apm_value_t = std::variant<apm_counter_no_acc_t, apm_counter_acc_t, apm_power_meter_acc_t>;

    union apm_error_t
    {
        struct{ 
            uint8_t src1_overflow : 1;
            uint8_t src1_invalid  : 1;
            uint8_t src2_overflow : 1;
            uint8_t src2_invalid  : 1;
            uint8_t load_overflow : 1;
            uint8_t load_invalid  : 1;
            uint8_t ch5v_limited  : 1;
            uint8_t reserved      : 1;
        }bits;
        uint8_t byte;
    };

    /**********************************************************************/
    /* API                                                                */
    /**********************************************************************/

    error_t aem1392x_get_version(const struct device *device, uint8_t *version);

    error_t aem1392x_configure_src_regulation_voltage_raw(const struct device *device, src_t src, uint8_t v_raw);
    error_t aem1392x_configure_src_regulation_voltage(const struct device *device, src_t src, float v);
    error_t aem1392x_configure_src_regulation_mppt(const struct device *device, src_t src, src_mppt_cfg_t mppt);

    error_t aem1392x_set_src_low_threshold(const struct device *device, src_t src, scr_low_threshold_t thr);
    error_t aem1392x_set_src_low_threshold_all(const struct device *device, scr_low_threshold_t thr_src1, scr_low_threshold_t thr_src2);
    std::expected<src_low_threshold_reg_t, error_t> aem1392x_get_src_low_threshold(const struct device *device);

    error_t aem1392x_set_storage_overdischarge_threshold_voltage_raw(const struct device *device, uint8_t raw);
    error_t aem1392x_set_storage_overdischarge_threshold_voltage(const struct device *device, float v);
    std::expected<uint8_t,error_t> aem1392x_get_storage_overdischarge_threshold_voltage_raw(const struct device *device);
    std::expected<float,error_t> aem1392x_get_storage_overdischarge_threshold_voltage(const struct device *device);

    error_t aem1392x_set_storage_charge_ready_threshold_voltage_raw(const struct device *device, uint8_t raw);
    error_t aem1392x_set_storage_charge_ready_threshold_voltage(const struct device *device, float v);
    std::expected<uint8_t,error_t> aem1392x_get_storage_charge_ready_threshold_voltage_raw(const struct device *device);
    std::expected<float,error_t> aem1392x_get_storage_charge_ready_threshold_voltage(const struct device *device);

    error_t aem1392x_set_buck_charge_ready_threshold_voltage_raw(const struct device *device, uint8_t raw);
    error_t aem1392x_set_buck_charge_ready_threshold_voltage(const struct device *device, float v);
    std::expected<uint8_t,error_t> aem1392x_get_buck_charge_ready_threshold_voltage_raw(const struct device *device);
    std::expected<float,error_t> aem1392x_get_buck_charge_ready_threshold_voltage(const struct device *device);

    error_t aem1392x_set_storage_overcharge_threshold_voltage_raw(const struct device *device, uint8_t raw);
    error_t aem1392x_set_storage_overcharge_threshold_voltage(const struct device *device, float v);
    std::expected<uint8_t,error_t> aem1392x_get_storage_overcharge_threshold_voltage_raw(const struct device *device);
    std::expected<float,error_t> aem1392x_get_storage_overcharge_threshold_voltage(const struct device *device);

    error_t aem1392x_set_src_boost_enabled(const struct device *device, src_t src, bool enabled, bool high_power);
    error_t aem1392x_set_src_boost_tmult(const struct device *device, src_t src, tmult_t mult);
    error_t aem1392x_configure_src_boost(const struct device *device, src_t src, boost_cfg_t cfg);
    std::expected<boost_cfg_t,error_t> aem1392x_get_src_boost_config(const struct device *device, src_t src);

    error_t aem1392x_configure_buck(const struct device *device, buck_cfg_t cfg);
    std::expected<buck_cfg_t,error_t> aem1392x_get_buck_config(const struct device *device);

    error_t aem1392x_configure_5v_charger(const struct device *device, voltage5v_t v);
    std::expected<voltage5v_t,error_t> aem1392x_get_5v_charger_configuration(const struct device *device);

    error_t aem1392x_configure_apm(const struct device *device, apm_window_t w, apm_mode_t m);
    error_t aem1392x_configure_apm(const struct device *device, apm_cfg_t c);
    error_t aem1392x_enable_apm(const struct device *device, bool src1, bool src2, bool buck, bool charger5v);
    std::expected<apm_cfg_t, error_t> aem1392x_get_apm_configuration(const struct device *device);

    error_t aem1392x_set_apm_accumulation_period(const struct device *device, uint8_t window_count);
    std::expected<uint8_t, error_t> aem1392x_get_apm_accumulation_period(const struct device *device);

    error_t aem1392x_configure_irq(const struct device *device, irq_event_t irq);
    std::expected<irq_event_t, error_t> aem1392x_get_irq_configuration(const struct device *device);

    std::expected<irq_event_t::reg_t, error_t> aem1392x_get_irq_state(const struct device *device);
    std::expected<status_t, error_t> aem1392x_get_status(const struct device *device);

    std::expected<src_regulation_t, error_t> aem1392x_get_src_regulation(const struct device *device, src_t src);

    std::expected<apm_value_t, error_t> aem1392x_get_apm_src1(const struct device *device);
    std::expected<apm_value_t, error_t> aem1392x_get_apm_src2(const struct device *device);
    std::expected<apm_value_t, error_t> aem1392x_get_apm_load(const struct device *device);
    std::expected<apm_charge_5v_t, error_t> aem1392x_get_apm_ch5v(const struct device *device);
    std::expected<apm_error_t, error_t> aem1392x_get_apm_error(const struct device *device);

    std::expected<float, error_t> aem1392x_get_storage_voltage(const struct device *device);
    std::expected<float, error_t> aem1392x_get_src_voltage(const struct device *device, src_t src);

    //commit configured i2c changes to system registers
    error_t aem1392x_commit(const struct device *device);
    std::expected<uint8_t, error_t> aem1392x_get_ctrl_state(const struct device *device);

    /**********************************************************************/
    /* Energy tracking                                                    */
    /**********************************************************************/
    struct energy_tracking_config_t
    {
        apm_mode_t mode = apm_mode_t::Counter; 
        apm_window_t win = apm_window_t::_233ms; 
        uint8_t period = 0;
        float src1_alpha_factor = 1.f;
        float src2_alpha_factor = 1.f;
        float load_alpha_factor = 1.f;
    };
    struct collected_energy_t
    {
        float energy;
        uint32_t periods;
    };
    struct collected_raw_energy_t
    {
        uint64_t raw_energy;
        uint32_t periods;
    };
    std::expected<void, error_t> aem1392x_start_energy_tracking(const struct device *device, energy_tracking_config_t energy_cfg = {});
    std::expected<void, error_t> aem1392x_stop_energy_tracking(const struct device *device);

    std::expected<collected_energy_t, apm_error_t> aem1392x_get_collected_energy_src1(const struct device *device, bool reset);
    std::expected<collected_raw_energy_t, apm_error_t> aem1392x_get_collected_apm_src1_raw(const struct device *device, bool reset);

    std::expected<collected_energy_t, apm_error_t> aem1392x_get_collected_energy_src2(const struct device *device, bool reset);
    std::expected<collected_raw_energy_t, apm_error_t> aem1392x_get_collected_apm_src2_raw(const struct device *device, bool reset);

    std::expected<collected_energy_t, apm_error_t> aem1392x_get_collected_energy_load(const struct device *device, bool reset);
    std::expected<collected_raw_energy_t, apm_error_t> aem1392x_get_collected_apm_load_raw(const struct device *device, bool reset);

    std::expected<collected_raw_energy_t, apm_error_t> aem1392x_get_collected_apm_5v(const struct device *device, bool reset);
};

#endif
