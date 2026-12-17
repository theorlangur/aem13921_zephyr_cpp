#ifndef AEM13921_PRIVATE_HPP_
#define AEM13921_PRIVATE_HPP_
#include <zephyr/drivers/sensor/aem13921.hpp>
#include <zephyr/drivers/i2c.h>
#include <zephyr/drivers/gpio.h>

#include <algorithm>
#include <iterator>

namespace epeas{

    enum class aem1392x_model_t 
    {
        AEM13920,
        AEM13921,
    };

    enum regs_t: uint8_t
    {
        Version                 = 0x00,

        Src1RegU0               = 0x01,
        Src1RegU1               = 0x02,

        Src2RegU0               = 0x03,
        Src2RegU1               = 0x04,

        VovDis                  = 0x05,
        VchRdy                  = 0x06,
        Vovch                   = 0x07,

        Boost1Cfg               = 0x08,
        Boost2Cfg               = 0x09,

        BuckCfg                 = 0x0a,
        VChargeReadyBuck        = 0x0b,
        Charger5V               = 0x0c,

        TempColdChargeThreshold = 0x0d,
        TempHotChargeThreshold  = 0x0e,
        TempColdDischThreshold  = 0x0f,
        TempHotDischThreshold   = 0x10,
        TempProtection          = 0x11,

        SrcLowThreshold         = 0x12,
        APM                     = 0x13,
        APMAcc                  = 0x14,

        IRQEnabled0             = 0x15,
        IRQEnabled1             = 0x16,

        Ctrl                    = 0x17,

        IRQFlag0                = 0x18,
        IRQFlag1                = 0x19,

        Status0                 = 0x1a,
        Status1                 = 0x1b,

        APM0Src1                = 0x1c,
        APM1Src1                = 0x1d,
        APM2Src1                = 0x1e,

        APM0Src2                = 0x1f,
        APM1Src2                = 0x20,
        APM2Src2                = 0x21,

        APM0Load                = 0x22,
        APM1Load                = 0x23,
        APM2Load                = 0x24,

        APM0Charge5V            = 0x25,
        APM1Charge5V            = 0x26,

        APMError                = 0x27,
        Temperature             = 0x28,
        StorageMonitor          = 0x29,
        Source1Monitor          = 0x2a,
        Source2Monitor          = 0x2b,

        PartNumber0             = 0xe0,
        PartNumber1             = 0xe1,
        PartNumber2             = 0xe2,
        PartNumber3             = 0xe3,
        PartNumber4             = 0xe4,
    };


    constexpr inline float kOverdischargeMin = 2.4f;
    constexpr inline float kOverdischargeStep = 0.01875f;
    constexpr inline float kOverdischargeMax = kOverdischargeMin + 0x3f*kOverdischargeStep;

    constexpr inline float kChargeReadyMin = 2.456f;
    constexpr inline float kChargeReadyStep = 0.01875f;
    constexpr inline float kChargeReadyMax = kChargeReadyMin + 0x63*kChargeReadyStep;

    constexpr inline float kBuckChargeReadyMin = 2.456f;
    constexpr inline float kBuckChargeReadyStep = 0.01875f;
    constexpr inline float kBuckChargeReadyMax = kBuckChargeReadyMin + 0x63*kBuckChargeReadyStep;

    constexpr inline float kOverchargeMin  = 2.7f;
    constexpr inline float kOverchargeStep = 0.01875f;
    constexpr inline float kOverchargeMax  = kOverdischargeMin + 0x65*kOverdischargeStep;

    union ctrl_reg_t{
        struct
        {
            uint8_t update    : 1;
            uint8_t reserved  : 1;
            uint8_t syncbusy  : 1;
            uint8_t reserved2 : 5;
        }bits;
        uint8_t byte;
    };

    union src_reg_t{
        struct
        {
            src_reg_mode_t mode  : 1;
            uint8_t v0           : 3;
            uint8_t reserved0    : 4;
            uint8_t v1           : 5;
            uint8_t reserved1    : 3;
        }bits_voltage;
        struct
        {
            src_reg_mode_t mode  : 1;
            mppt_ratio_t ratio   : 3;
            uint8_t reserved0    : 4;
            mppt_wait_t wait     : 3;
            mppt_period_t period : 3;
            uint8_t reserved1    : 2;
        }bits_mppt;
        struct{
            uint8_t b0 = 0;
            uint8_t b1 = 0;
        }bytes={};

        static float g_ConstantVoltageLookup[256];

        void set_voltage_raw(uint8_t v)
        {
            bits_voltage.mode = src_reg_mode_t::ConstantVoltage;
            bits_voltage.v0 = v & 0b00000111;
            bits_voltage.v1 = (v >> 3) & 0b00011111;
        }

        void set_voltage(float v)
        {
            const auto b = std::begin(g_ConstantVoltageLookup);
            const auto e = std::end(g_ConstantVoltageLookup);
            auto i = std::lower_bound(b, e, v);
            if (i >= (b + 0xc6))//same voltage of 4.455 assumed
                return set_voltage_raw(255);
            if ((v - *i) <= (*(i + 1) - v))
                return set_voltage_raw(i - b);
            else
                return set_voltage_raw(i + 1 - b);
        }

        uint8_t get_voltage_raw() const
        {
            return bits_voltage.v0 + (bits_voltage.v1 << 3);
        }
    };

    int aem1392x_init(const struct device *device);
    int aem1392x_wait_ready(const struct device *device);
    int aem1392x_configure_src_regultation(const struct device *device, regs_t first_reg, src_reg_t cfg);
    std::expected<src_reg_t,error_t> aem1392x_get_src_regultation(const struct device *device, regs_t first_reg);


    struct aem1392x_apm_data {
        uint64_t raw_sum = 0;
        float last_power = 0;
        float energy_sum = 0;
        uint32_t periods_accumulated = 0;
        float factor_alpha = 1.f;
    };

    struct aem1392x_data {
        const struct device *aem_device = nullptr;
        struct gpio_callback aem_cb_data;
        struct k_work aem_work;
        uint8_t version;
        uint8_t apm_acc_period = 0;
        apm_mode_t apm_mode = apm_mode_t::PowerMeter;
        apm_window_t apm_window = apm_window_t::_233ms;
        bool apm_tracking_enabled = false;
        aem1392x_apm_data apm_src1;
        aem1392x_apm_data apm_src2;
        aem1392x_apm_data apm_load;
        aem1392x_apm_data apm_5v;
        apm_error_t apm_accumulated_error{};
    };

    struct aem1392x_config {
        ::i2c_dt_spec bus;
        ::gpio_dt_spec irq_gpio; /* Holds the optional GPIO spec */
        aem1392x_model_t model;
    };
}

#endif
