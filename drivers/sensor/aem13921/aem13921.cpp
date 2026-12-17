#include "aem13921.hpp"
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(AEM1392X, CONFIG_SENSOR_LOG_LEVEL);

namespace epeas{
    namespace{
        template<class... O>
        struct overloaded:O...
        {
            using O::operator()...;
        };
        template<class... O>
        overloaded(O... o)->overloaded<O...>;
    }

    float src_reg_t::g_ConstantVoltageLookup[] = {
        // 0x00 - 0x07 (extrapolated down by ~7.5 mV step)
        0.023f, 0.030f, 0.038f, 0.045f, 0.053f, 0.060f, 0.068f, 0.075f,
        // 0x08 - 0x0F
        0.083f, 0.090f, 0.098f, 0.105f, 0.113f, 0.120f, 0.128f, 0.135f,
        // 0x10 - 0x17
        0.143f, 0.150f, 0.158f, 0.165f, 0.173f, 0.180f, 0.188f, 0.195f,
        // 0x18 - 0x1F
        0.203f, 0.210f, 0.218f, 0.225f, 0.233f, 0.240f, 0.248f, 0.255f,
        // 0x20 - 0x27
        0.263f, 0.270f, 0.278f, 0.285f, 0.293f, 0.300f, 0.315f, 0.330f,
        // 0x28 - 0x2F
        0.345f, 0.360f, 0.375f, 0.390f, 0.405f, 0.420f, 0.435f, 0.450f,
        // 0x30 - 0x37
        0.465f, 0.480f, 0.495f, 0.510f, 0.525f, 0.540f, 0.555f, 0.570f,
        // 0x38 - 0x3F
        0.585f, 0.600f, 0.615f, 0.630f, 0.645f, 0.660f, 0.675f, 0.690f,
        // 0x40 - 0x47
        0.705f, 0.720f, 0.735f, 0.750f, 0.765f, 0.780f, 0.795f, 0.810f,
        // 0x48 - 0x4F
        0.825f, 0.840f, 0.855f, 0.870f, 0.885f, 0.900f, 0.915f, 0.930f,
        // 0x50 - 0x57
        0.945f, 0.960f, 0.975f, 0.990f, 1.005f, 1.020f, 1.035f, 1.050f,
        // 0x58 - 0x5F
        1.065f, 1.080f, 1.095f, 1.110f, 1.125f, 1.140f, 1.155f, 1.170f,
        // 0x60 - 0x67
        1.185f, 1.200f, 1.215f, 1.230f, 1.245f, 1.260f, 1.275f, 1.290f,
        // 0x68 - 0x6F
        1.305f, 1.320f, 1.335f, 1.350f, 1.365f, 1.380f, 1.395f, 1.410f,
        // 0x70 - 0x77
        1.425f, 1.440f, 1.455f, 1.470f, 1.478f, 1.500f, 1.522f, 1.545f,
        // 0x78 - 0x7F
        1.567f, 1.590f, 1.612f, 1.634f, 1.657f, 1.679f, 1.701f, 1.724f,
        // 0x80 - 0x87
        1.746f, 1.769f, 1.791f, 1.813f, 1.836f, 1.858f, 1.881f, 1.903f,
        // 0x88 - 0x8F
        1.925f, 1.948f, 1.970f, 1.993f, 2.015f, 2.037f, 2.060f, 2.082f,
        // 0x90 - 0x97
        2.104f, 2.127f, 2.149f, 2.172f, 2.194f, 2.227f, 2.273f, 2.318f,
        // 0x98 - 0x9F
        2.364f, 2.409f, 2.455f, 2.500f, 2.545f, 2.591f, 2.636f, 2.682f,
        // 0xA0 - 0xA7
        2.727f, 2.773f, 2.818f, 2.864f, 2.909f, 2.955f, 3.000f, 3.045f,
        // 0xA8 - 0xAF
        3.091f, 3.136f, 3.182f, 3.227f, 3.273f, 3.318f, 3.364f, 3.409f,
        // 0xB0 - 0xB7
        3.455f, 3.500f, 3.545f, 3.591f, 3.636f, 3.682f, 3.727f, 3.773f,
        // 0xB8 - 0xBF
        3.818f, 3.864f, 3.909f, 3.955f, 4.000f, 4.045f, 4.091f, 4.136f,
        // 0xC0 - 0xC7
        4.182f, 4.227f, 4.273f, 4.318f, 4.364f, 4.409f, 4.455f, 4.455f,
        // 0xC8 - 0xCF
        4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f,
        // 0xD0 - 0xD7
        4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f,
        // 0xD8 - 0xDF
        4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f,
        // 0xE0 - 0xE7
        4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f,
        // 0xE8 - 0xEF
        4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f,
        // 0xF0 - 0xF7
        4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f,
        // 0xF8 - 0xFF
        4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f, 4.455f
    };
    static_assert(std::size(src_reg_t::g_ConstantVoltageLookup) == 256);

    float g_V5ChargerVoltage[] = {
        2.65f,//0x00
        2.75f,//0x01
        2.85f,//0x02
        2.95f,//0x03
        3.05f,//0x04
        3.15f,//0x05
        3.25f,//0x06
        3.30f,//0x07
        3.35f,//0x08
        3.40f,//0x09
        3.45f,//0x0a
        3.50f,//0x0b
        3.55f,//0x0c
        3.60f,//0x0d
        3.65f,//0x0e
        3.70f,//0x0f
        3.75f,//0x10
        3.80f,//0x11
        3.85f,//0x12
        3.90f,//0x13
        3.95f,//0x14
        4.00f,//0x15
        4.05f,//0x16
        4.10f,//0x17
        4.15f,//0x18
        4.20f,//0x19
        4.25f,//0x1a
        4.30f,//0x1b
        4.40f,//0x1c
        4.50f,//0x1d
        4.60f,//0x1e
        4.70f,//0x1f
    };

    /**********************************************************************/
    /* voltage5v_t                                                        */
    /**********************************************************************/
    voltage5v_t::voltage5v_t(uint8_t raw):
        bits{
            .enabled = 1,
            .enabled_cv = 1,
            .threshold = raw
        }
    {
    }

    voltage5v_t::voltage5v_t(float v):
        bits{
            .enabled = 1,
            .enabled_cv = 1
        }
    {
        set_voltage(v);
    }

    float voltage5v_t::get_voltage() const
    {
        return g_V5ChargerVoltage[bits.threshold];
    }

    void voltage5v_t::set_voltage(float v)
    {
        v = std::clamp(v, 2.65f, 4.70f);
        const auto b = std::begin(g_V5ChargerVoltage);
        const auto e = std::end(g_V5ChargerVoltage);
        auto i = std::lower_bound(b, e, v);
        if (i == e)//same voltage of 4.455 assumed
            bits.threshold = 0x1f;
        if ((v - *i) <= (*(i + 1) - v))
            bits.threshold = uint8_t(i - b);
        else
            bits.threshold = uint8_t(i + 1 - b);
    }



    /**********************************************************************/
    /* irq_en_t                                                           */
    /**********************************************************************/
    void irq_event_t::set_i2c_ready(bool v)
    {
        reg.bits.i2c_ready = v;
        changed_bytes.bits.i2c_ready = true;
    }

    void irq_event_t::set_v_overdischarge(bool v)
    {
        reg.bits.v_ovdis_cross = v;
        changed_bytes.bits.v_ovdis_cross = true;
    }

    void irq_event_t::set_v_charge_ready(bool v)
    {
        reg.bits.v_charge_ready = v;
        changed_bytes.bits.v_charge_ready = true;
    }

    void irq_event_t::set_v_overcharge(bool v)
    {
        reg.bits.v_overcharge = v;
        changed_bytes.bits.v_overcharge = true;
    }

    void irq_event_t::set_src_low(bool v)
    {
        reg.bits.src_low = v;
        changed_bytes.bits.src_low = true;
    }

    void irq_event_t::set_charge_temperature(bool v)
    {
        reg.bits.charge_temperature = v;
        changed_bytes.bits.charge_temperature = true;
    }

    void irq_event_t::set_discharge_temperature(bool v)
    {
        reg.bits.discharge_temperature = v;
        changed_bytes.bits.discharge_temperature = true;
    }

    void irq_event_t::set_charge_5v_connected(bool v)
    {
        reg.bits.charger_5v_connected = v;
        changed_bytes.bits.charger_5v_connected = true;
    }

    void irq_event_t::set_src1_mppt_start(bool v)
    {
        reg.bits.src1_mppt_start = v;
        changed_bytes.bits.src1_mppt_start = true;
    }

    void irq_event_t::set_src1_mppt_done(bool v)
    {
        reg.bits.src1_mppt_done = v;
        changed_bytes.bits.src1_mppt_done = true;
    }

    void irq_event_t::set_src2_mppt_start(bool v)
    {
        reg.bits.src2_mppt_start = v;
        changed_bytes.bits.src2_mppt_start = true;
    }

    void irq_event_t::set_src2_mppt_done(bool v)
    {
        reg.bits.src2_mppt_done = v;
        changed_bytes.bits.src2_mppt_done = true;
    }

    void irq_event_t::set_storage_voltage_measured(bool v)
    {
        reg.bits.storage_voltage_measured = v;
        changed_bytes.bits.storage_voltage_measured = true;
    }

    void irq_event_t::set_temperature_measured(bool v)
    {
        reg.bits.temperature_measured = v;
        changed_bytes.bits.temperature_measured = true;
    }

    void irq_event_t::set_apm_done(bool v)
    {
        reg.bits.apm_done = v;
        changed_bytes.bits.apm_done = true;
    }

    void irq_event_t::set_apm_error(bool v)
    {
        reg.bits.apm_error = v;
        changed_bytes.bits.apm_error = true;
    }

    void irq_event_t::mark_all_changed()
    {
        changed_bytes.bytes[0] = 0xff;
        changed_bytes.bytes[1] = 0xff;
    }

    int aem1392x_init(const struct device *dev)
    {
        const aem1392x_config *cfg = (const aem1392x_config *)dev->config;

        if (!i2c_is_ready_dt(&cfg->bus)) {
            LOG_ERR("Device not ready.");
            return -ENODEV;
        }

        uint8_t part_num[5];
        int err; 
        err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::PartNumber0, &part_num[4]);
        if (err < 0) return err;
        err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::PartNumber1, &part_num[3]);
        if (err < 0) return err;
        err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::PartNumber2, &part_num[2]);
        if (err < 0) return err;
        err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::PartNumber3, &part_num[1]);
        if (err < 0) return err;
        err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::PartNumber4, &part_num[0]);
        if (err < 0) return err;

        if (part_num[0] != '1'
         || part_num[1] != '3'
         || part_num[2] != '9'
         || part_num[3] != '2'
         || part_num[4] != '1'
         )
            return -ENOTSUP;

        err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::PartNumber4, &part_num[0]);

        epeas::aem1392x_data *data = (epeas::aem1392x_data *)dev->data;
        err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::Version, &data->version);
        if (err < 0) return err;

        if (auto r = aem1392x_get_apm_accumulation_period(dev); !r)
            return r.error();

        if (auto r = aem1392x_get_apm_configuration(dev); !r)
            return r.error();

        data->aem_device = dev;

        return 0;
    }

    int aem1392x_wait_ready(const struct device *dev)
    {
        const aem1392x_config *cfg = (const aem1392x_config *)dev->config;
        int err;
        ctrl_reg_t r;
        do{
            err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::Ctrl, &r.byte);
        }while((err == 0) && r.bits.syncbusy);
        return err;
    }

    int aem1392x_get_version(const struct device *device, uint8_t *version)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        return i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::Version, version);
    }

    int aem1392x_configure_src_regultation(const struct device *device, regs_t first_reg, src_reg_t srccfg)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        int err;
        if ((err = i2c_reg_write_byte_dt(&cfg->bus, first_reg, srccfg.bytes.b0)) < 0)
            return err;
        return i2c_reg_write_byte_dt(&cfg->bus, first_reg + 1, srccfg.bytes.b1);
    }

    std::expected<src_reg_t,error_t> aem1392x_get_src_regultation(const struct device *device, regs_t first_reg)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        src_reg_t res;
        int err;
        if ((err = i2c_reg_read_byte_dt(&cfg->bus, first_reg, &res.bytes.b0)) < 0)
            return std::unexpected(err);
        if ((err = i2c_reg_read_byte_dt(&cfg->bus, first_reg + 1, &res.bytes.b1)) < 0)
            return std::unexpected(err);
        return res;
    }

    int aem1392x_configure_src_regulation_voltage_raw(const struct device *device, src_t src, uint8_t v_raw)
    {
        src_reg_t r;
        r.set_voltage_raw(v_raw);
        return aem1392x_configure_src_regultation(device, src == src_t::_1 ? regs_t::Src1RegU0 : regs_t::Src2RegU0, r);
    }

    int aem1392x_configure_src_regulation_voltage(const struct device *device, src_t src, float v)
    {
        src_reg_t r;
        r.set_voltage(v);
        return aem1392x_configure_src_regultation(device, src == src_t::_1 ? regs_t::Src1RegU0 : regs_t::Src2RegU0, r);
    }

    int aem1392x_configure_src_regulation_mppt(const struct device *device, src_t src, src_mppt_cfg_t mppt)
    {
        src_reg_t r;
        r.bits_mppt.mode = src_reg_mode_t::MPPT;
        r.bits_mppt.ratio = mppt.ratio;
        r.bits_mppt.wait = mppt.wait;
        r.bits_mppt.period = mppt.period;
        return aem1392x_configure_src_regultation(device, src == src_t::_1 ? regs_t::Src1RegU0 : regs_t::Src2RegU0, r);
    }

    std::expected<src_regulation_t, error_t> aem1392x_get_src_regulation(const struct device *device, src_t src)
    {
        auto r = aem1392x_get_src_regultation(device, src == src_t::_1 ? regs_t::Src1RegU0 : regs_t::Src2RegU0);
        if (!r)
            return std::unexpected(r.error());
        src_regulation_t res;
        auto srcReg = *r;
        if (srcReg.bits_mppt.mode == src_reg_mode_t::MPPT)
        {
            res = src_mppt_cfg_t{
                .ratio = srcReg.bits_mppt.ratio,
                .wait = srcReg.bits_mppt.wait,
                .period = srcReg.bits_mppt.period
            };
        }else
        {
            uint8_t vr = srcReg.get_voltage_raw();
            res = src_const_voltage_t{src_reg_t::g_ConstantVoltageLookup[vr], vr};
        }
        return res;
    }

    int aem1392x_set_src_low_threshold(const struct device *device, src_t src, scr_low_threshold_t thr)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        src_low_threshold_reg_t r;
        uint8_t mask = 0b00000111;
        if (src == src_t::_1)
            r.bits.src1threshold = thr;
        else
        {
            r.bits.src2threshold = thr;
            mask <<= 3;
        }
        return i2c_reg_update_byte_dt(&cfg->bus, epeas::regs_t::SrcLowThreshold, mask, r.byte);
    }

    int aem1392x_set_src_low_threshold_all(const struct device *device, scr_low_threshold_t thr_src1, scr_low_threshold_t thr_src2)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        src_low_threshold_reg_t r;
        r.bits.src1threshold = thr_src1;
        r.bits.src2threshold = thr_src2;
        return i2c_reg_write_byte_dt(&cfg->bus, epeas::regs_t::SrcLowThreshold, r.byte);
    }

    std::expected<src_low_threshold_reg_t, error_t> aem1392x_get_src_low_threshold(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        src_low_threshold_reg_t res;
        int err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::SrcLowThreshold, &res.byte);
        if (err < 0)
            return std::unexpected(err);
        return res;
    }

    int aem1392x_set_storage_overdischarge_threshold_voltage_raw(const struct device *device, uint8_t raw)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        return i2c_reg_write_byte_dt(&cfg->bus, epeas::regs_t::VovDis, raw);
    }

    int aem1392x_set_storage_overdischarge_threshold_voltage(const struct device *device, float v)
    {
        v = std::clamp(v, kOverdischargeMin, kOverdischargeMax);
        uint8_t raw = (v - kOverdischargeMin) / kOverdischargeStep;
        return aem1392x_set_storage_overdischarge_threshold_voltage_raw(device, raw);
    }

    std::expected<uint8_t,error_t> aem1392x_get_storage_overdischarge_threshold_voltage_raw(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        uint8_t res;
        int err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::VovDis, &res);
        if (err < 0)
            return std::unexpected(err);
        return res;
    }

    std::expected<float,error_t> aem1392x_get_storage_overdischarge_threshold_voltage(const struct device *device)
    {
        return aem1392x_get_storage_overdischarge_threshold_voltage_raw(device).transform([](uint8_t v)->float{
            return kOverdischargeMin + v * kOverdischargeStep;
        });
    }


    error_t aem1392x_set_storage_charge_ready_threshold_voltage_raw(const struct device *device, uint8_t raw)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        return i2c_reg_write_byte_dt(&cfg->bus, epeas::regs_t::VchRdy, raw);
    }

    error_t aem1392x_set_storage_charge_ready_threshold_voltage(const struct device *device, float v)
    {
        v = std::clamp(v, kChargeReadyMin, kChargeReadyMax);
        uint8_t raw = (v - kChargeReadyMin) / kChargeReadyStep;
        return aem1392x_set_storage_charge_ready_threshold_voltage_raw(device, raw);
    }

    std::expected<uint8_t,error_t> aem1392x_get_storage_charge_ready_threshold_voltage_raw(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        uint8_t res;
        int err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::VchRdy, &res);
        if (err < 0)
            return std::unexpected(err);
        return res;
    }

    std::expected<float,error_t> aem1392x_get_storage_charge_ready_threshold_voltage(const struct device *device)
    {
        return aem1392x_get_storage_charge_ready_threshold_voltage_raw(device).transform([](uint8_t v)->float{
            return kChargeReadyMin + v * kChargeReadyStep;
        });
    }

    error_t aem1392x_set_buck_charge_ready_threshold_voltage_raw(const struct device *device, uint8_t raw)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        return i2c_reg_write_byte_dt(&cfg->bus, epeas::regs_t::VChargeReadyBuck, raw);
    }

    error_t aem1392x_set_buck_charge_ready_threshold_voltage(const struct device *device, float v)
    {
        v = std::clamp(v, kBuckChargeReadyMin, kBuckChargeReadyMax);
        uint8_t raw = (v - kBuckChargeReadyMin) / kBuckChargeReadyStep;
        return aem1392x_set_buck_charge_ready_threshold_voltage_raw(device, raw);
    }

    std::expected<uint8_t,error_t> aem1392x_get_buck_charge_ready_threshold_voltage_raw(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        uint8_t res;
        int err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::VChargeReadyBuck, &res);
        if (err < 0)
            return std::unexpected(err);
        return res;
    }

    std::expected<float,error_t> aem1392x_get_buck_charge_ready_threshold_voltage(const struct device *device)
    {
        return aem1392x_get_buck_charge_ready_threshold_voltage_raw(device).transform([](uint8_t v)->float{
            return kBuckChargeReadyMin + v * kBuckChargeReadyStep;
        });
    }

    error_t aem1392x_set_storage_overcharge_threshold_voltage_raw(const struct device *device, uint8_t raw)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        return i2c_reg_write_byte_dt(&cfg->bus, epeas::regs_t::Vovch, raw);
    }

    error_t aem1392x_set_storage_overcharge_threshold_voltage(const struct device *device, float v)
    {
        v = std::clamp(v, kOverchargeMin, kOverchargeMax);
        uint8_t raw = (v - kOverchargeMin) / kOverchargeStep;
        return aem1392x_set_storage_overcharge_threshold_voltage_raw(device, raw);
    }

    std::expected<uint8_t,error_t> aem1392x_get_storage_overcharge_threshold_voltage_raw(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        uint8_t res;
        int err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::Vovch, &res);
        if (err < 0)
            return std::unexpected(err);
        return res;
    }

    std::expected<float,error_t> aem1392x_get_storage_overcharge_threshold_voltage(const struct device *device)
    {
        return aem1392x_get_buck_charge_ready_threshold_voltage_raw(device).transform([](uint8_t v)->float{
            if (v > 0x65) v = 0x65;
            return kOverchargeMin + v * kOverchargeStep;
        });
    }

    error_t aem1392x_set_src_boost_enabled(const struct device *device, src_t src, bool enabled, bool high_power)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        boost_cfg_t r;
        uint8_t mask = 0b00000011;
        r.bits.enabled = enabled;
        r.bits.high_power = high_power;
        return i2c_reg_update_byte_dt(&cfg->bus, src == src_t::_1 ? epeas::regs_t::Boost1Cfg : epeas::regs_t::Boost2Cfg, mask, r.byte);
    }

    error_t aem1392x_set_src_boost_tmult(const struct device *device, src_t src, tmult_t mult)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        boost_cfg_t r;
        uint8_t mask = 0b00011100;
        r.bits.mult = mult;
        return i2c_reg_update_byte_dt(&cfg->bus, src == src_t::_1 ? epeas::regs_t::Boost1Cfg : epeas::regs_t::Boost2Cfg, mask, r.byte);
    }

    error_t aem1392x_configure_src_boost(const struct device *device, src_t src, boost_cfg_t r)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        return i2c_reg_write_byte_dt(&cfg->bus, src == src_t::_1 ? epeas::regs_t::Boost1Cfg : epeas::regs_t::Boost2Cfg, r.byte);
    }

    std::expected<boost_cfg_t,error_t> aem1392x_get_src_boost_config(const struct device *device, src_t src)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        boost_cfg_t r;
        int err = i2c_reg_read_byte_dt(&cfg->bus, src == src_t::_1 ? epeas::regs_t::Boost1Cfg : epeas::regs_t::Boost2Cfg, &r.byte);
        if (err < 0)
            return std::unexpected(err);
        return r;
    }

    error_t aem1392x_configure_buck(const struct device *device, buck_cfg_t r)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        return i2c_reg_write_byte_dt(&cfg->bus, epeas::regs_t::BuckCfg, r.byte);
    }

    std::expected<buck_cfg_t,error_t> aem1392x_get_buck_config(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        buck_cfg_t r;
        int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::BuckCfg, &r.byte);
        if (err < 0)
            return std::unexpected(err);
        return r;
    }

    error_t aem1392x_configure_5v_charger(const struct device *device, voltage5v_t v)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        return i2c_reg_write_byte_dt(&cfg->bus, epeas::regs_t::Charger5V, v.byte);
    }

    std::expected<voltage5v_t,error_t> aem1392x_get_5v_charger_configuration(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        voltage5v_t r;
        int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::Charger5V, &r.byte);
        if (err < 0)
            return std::unexpected(err);
        return r;
    }


    error_t aem1392x_configure_apm(const struct device *device, apm_window_t w, apm_mode_t m)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        apm_cfg_t r;
        r.bits.mode = m;
        r.bits.win = w;
        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        data->apm_mode = m;
        data->apm_window = w;
        return i2c_reg_update_byte_dt(&cfg->bus, epeas::regs_t::APM, 0b00110000, r.byte);
    }

    error_t aem1392x_configure_apm(const struct device *device, apm_cfg_t c)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        int err = i2c_reg_write_byte_dt(&cfg->bus, epeas::regs_t::APM, c.byte);
        if (err < 0) return err;
        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        data->apm_mode = c.bits.mode;
        data->apm_window = c.bits.win;
        return err;
    }

    error_t aem1392x_enable_apm(const struct device *device, bool src1, bool src2, bool buck, bool charger5v)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        apm_cfg_t r;
        r.bits.src1 = src1;
        r.bits.src2 = src2;
        r.bits.buck = buck;
        r.bits.ch5v = charger5v;
        return i2c_reg_update_byte_dt(&cfg->bus, epeas::regs_t::APM, 0b00001111, r.byte);
    }

    std::expected<apm_cfg_t, error_t> aem1392x_get_apm_configuration(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        apm_cfg_t r;
        int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM, &r.byte);
        if (err < 0)
            return std::unexpected(err);
        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        data->apm_mode = r.bits.mode;
        data->apm_window = r.bits.win;
        return r;
    }

    error_t aem1392x_set_apm_accumulation_period(const struct device *device, uint8_t window_count)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        if (int err = i2c_reg_write_byte_dt(&cfg->bus, epeas::regs_t::APMAcc, window_count); err < 0)
            return err;
        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        data->apm_acc_period = window_count;
        return 0;
    }

    std::expected<uint8_t, error_t> aem1392x_get_apm_accumulation_period(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        uint8_t r;
        int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APMAcc, &r);
        if (err < 0)
            return std::unexpected(err);

        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        data->apm_acc_period = r;
        return r;
    }

    error_t aem1392x_configure_irq(const struct device *device, irq_event_t irq)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        int err = 0;
        if (irq.changed_bytes.bytes[0])
            err = i2c_reg_update_byte_dt(&cfg->bus, epeas::regs_t::IRQEnabled0, irq.changed_bytes.bytes[0], irq.reg.bytes[0]);
        if (err < 0) return err;
        if (irq.changed_bytes.bytes[1])
            err = i2c_reg_update_byte_dt(&cfg->bus, epeas::regs_t::IRQEnabled1, irq.changed_bytes.bytes[1], irq.reg.bytes[1]);
        return err;
    }

    std::expected<irq_event_t, error_t> aem1392x_get_irq_configuration(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        irq_event_t irq;
        int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::IRQEnabled0, &irq.reg.bytes[0]);
        if (err < 0)
            return std::unexpected(err);
        err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::IRQEnabled1, &irq.reg.bytes[1]);
        if (err < 0)
            return std::unexpected(err);
        return irq;
    }

    std::expected<irq_event_t::reg_t, error_t> aem1392x_get_irq_state(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        irq_event_t::reg_t irq;
        int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::IRQFlag0, &irq.bytes[0]);
        if (err < 0)
            return std::unexpected(err);
        err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::IRQFlag1, &irq.bytes[1]);
        if (err < 0)
            return std::unexpected(err);
        return irq;
    }

    std::expected<status_t, error_t> aem1392x_get_status(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        status_t s;
        int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::Status0, &s.bytes[0]);
        if (err < 0)
            return std::unexpected(err);
        err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::Status1, &s.bytes[1]);
        if (err < 0)
            return std::unexpected(err);
        return s;
    }

    std::expected<apm_value_t, error_t> aem1392x_get_apm_src1(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        const epeas::aem1392x_data *data = (const epeas::aem1392x_data *)device->data;
        if (data->apm_mode == apm_mode_t::PowerMeter)
        {
            apm_power_meter_acc_t r;
            int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM0Src1, &r.bytes[0]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM1Src1, &r.bytes[1]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM2Src1, &r.bytes[2]);
            if (err < 0) return std::unexpected(err);
            return r;
        }

        if (!data->apm_acc_period)
        {
            apm_counter_no_acc_t r;
            int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM0Src1, &r.bytes[0]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM1Src1, &r.bytes[1]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM2Src1, &r.bytes[2]);
            if (err < 0) return std::unexpected(err);
            return r;
        }
        else
        {
            apm_counter_acc_t r;
            int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM0Src1, &r.bytes[0]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM1Src1, &r.bytes[1]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM2Src1, &r.bytes[2]);
            if (err < 0) return std::unexpected(err);
            return r;
        }
    }

    std::expected<apm_value_t, error_t> aem1392x_get_apm_src2(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        const epeas::aem1392x_data *data = (const epeas::aem1392x_data *)device->data;
        if (data->apm_mode == apm_mode_t::PowerMeter)
        {
            apm_power_meter_acc_t r;
            int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM0Src2, &r.bytes[0]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM1Src2, &r.bytes[1]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM2Src2, &r.bytes[2]);
            if (err < 0) return std::unexpected(err);
            return r;
        }

        if (!data->apm_acc_period)
        {
            apm_counter_no_acc_t r;
            int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM0Src2, &r.bytes[0]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM1Src2, &r.bytes[1]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM2Src2, &r.bytes[2]);
            if (err < 0) return std::unexpected(err);
            return r;
        }
        else
        {
            apm_counter_acc_t r;
            int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM0Src2, &r.bytes[0]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM1Src2, &r.bytes[1]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM2Src2, &r.bytes[2]);
            if (err < 0) return std::unexpected(err);
            return r;
        }
    }

    std::expected<apm_value_t, error_t> aem1392x_get_apm_load(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        const epeas::aem1392x_data *data = (const epeas::aem1392x_data *)device->data;
        if (data->apm_mode == apm_mode_t::PowerMeter)
        {
            apm_power_meter_acc_t r;
            int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM0Load, &r.bytes[0]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM1Load, &r.bytes[1]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM2Load, &r.bytes[2]);
            if (err < 0) return std::unexpected(err);
            return r;
        }

        if (!data->apm_acc_period)
        {
            apm_counter_no_acc_t r;
            int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM0Load, &r.bytes[0]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM1Load, &r.bytes[1]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM2Load, &r.bytes[2]);
            if (err < 0) return std::unexpected(err);
            return r;
        }
        else
        {
            apm_counter_acc_t r;
            int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM0Load, &r.bytes[0]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM1Load, &r.bytes[1]);
            if (err < 0) return std::unexpected(err);
            err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM2Load, &r.bytes[2]);
            if (err < 0) return std::unexpected(err);
            return r;
        }
    }

    std::expected<apm_charge_5v_t, error_t> aem1392x_get_apm_ch5v(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        apm_charge_5v_t r;
        int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM0Charge5V, &r.bytes[0]);
        if (err < 0) return std::unexpected(err);
        err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APM1Charge5V, &r.bytes[1]);
        if (err < 0) return std::unexpected(err);
        return r;
    }

    std::expected<apm_error_t, error_t> aem1392x_get_apm_error(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        apm_error_t r;
        int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::APMError, &r.byte);
        if (err < 0) return std::unexpected(err);
        return r;
    }

    std::expected<float, error_t> aem1392x_get_storage_voltage(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        uint8_t r;
        int err = i2c_reg_read_byte_dt(&cfg->bus,epeas::regs_t::StorageMonitor, &r);
        if (err < 0) return std::unexpected(err);
        return r * 4.8f / 256;
    }

    std::expected<float, error_t> aem1392x_get_src_voltage(const struct device *device, src_t src)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        uint8_t r;
        uint8_t reg = src == src_t::_1 ? epeas::regs_t::Source1Monitor : epeas::regs_t::Source2Monitor;
        int err = i2c_reg_read_byte_dt(&cfg->bus, reg, &r);
        if (err < 0) return std::unexpected(err);
        if (r <= 0x06) return 0.113f;
        if (r <= 0x12) return 0.09f + (2 * r - 9) * 0.0075f;
        if (r <= 0x39) return 0.3f + (2 * r - 37) * 0.015f;
        if (r < 0x68) return std::unexpected(-EINVAL);
        if (r <= 0x79) return (0.3f + (2 * r - 165) * 0.015f) / 0.67f;
        if (r < 0x9f) return std::unexpected(-EINVAL);
        if (r <= 0xb9) return (0.3f + (2 * r - 293) * 0.015f) / 0.33f;
        return r * 4.8f / 256;
    }

    int aem1392x_commit(const struct device *device)
    {
        int err = epeas::aem1392x_wait_ready(device);
        if (err < 0) return err;
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        epeas::ctrl_reg_t r;
        r.bits.update = 1;
        err = i2c_reg_write_byte_dt(&cfg->bus, epeas::regs_t::Ctrl, r.byte);
        if (err < 0) return err;
        return epeas::aem1392x_wait_ready(device);
    }

    std::expected<uint8_t, error_t> aem1392x_get_ctrl_state(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        uint8_t r;
        int err = i2c_reg_read_byte_dt(&cfg->bus, epeas::regs_t::Ctrl, &r);
        if (err < 0) return std::unexpected(err);
        return r;
    }

    aem1392x_data* get_data_from(struct k_work *work)
    {
        return reinterpret_cast<aem1392x_data*>(size_t(work) - offsetof(aem1392x_data, aem_work));
    }

    aem1392x_data* get_data_from(struct gpio_callback *cb)
    {
        return reinterpret_cast<aem1392x_data*>(size_t(cb) - offsetof(aem1392x_data, aem_cb_data));
    }

    static void aem_work_handler(struct k_work *work)
    {
        auto *pData = get_data_from(work);
        auto *pDev = pData->aem_device;
        auto state = epeas::aem1392x_get_irq_state(pDev);
        if (state)
        {
            auto s = *state;
            if (s.bits.apm_done)
            {
                const float win = pData->apm_window == apm_window_t::_233ms ? 0.233f : 0.116f;
                auto add_apm = [pData, win](aem1392x_apm_data &total, const auto &apm, const char *pPrefix){
                    if (apm)
                    {
                        ++total.periods_accumulated;
                        std::visit(
                                overloaded{
                                [&](const epeas::apm_counter_acc_t &rv) { total.raw_sum += rv.get_value(); },
                                [&](const epeas::apm_counter_no_acc_t &rv) { total.raw_sum += rv.value.counter; },
                                [&](const epeas::apm_power_meter_acc_t &rv) { 
                                        auto avg_power_raw = rv.get_value() / (pData->apm_acc_period + 1);
                                        total.raw_sum += rv.get_value();
                                        total.last_power = avg_power_raw * total.factor_alpha;
                                        total.energy_sum += total.last_power * (pData->apm_acc_period + 1) * win;
                                    }
                                },
                                *apm
                                );
                    }else
                    {
                        LOG_ERR("%s: failed with %d %s", pPrefix, apm.error(), strerror(apm.error()));
                    }
                };

                {
                    auto apm_load = epeas::aem1392x_get_apm_load(pDev);
                    add_apm(pData->apm_load, apm_load, "APM Load");
                }

                {
                    auto apm_src1 = epeas::aem1392x_get_apm_src1(pDev);
                    add_apm(pData->apm_src1, apm_src1, "APM Src1");
                }

                {
                    auto apm_src2 = epeas::aem1392x_get_apm_src2(pDev);
                    add_apm(pData->apm_src2, apm_src2, "APM Src2");
                }

                {
                    auto apm_5v = epeas::aem1392x_get_apm_ch5v(pDev);
                    if (apm_5v)
                    {
                        pData->apm_5v.raw_sum += apm_5v->value;
                    }else
                    {
                        LOG_ERR("apm 5v: failed with %d %s", apm_5v.error(), strerror(apm_5v.error()));
                    }
                }
            }

            if (s.bits.apm_error)
            {
                auto apm_err = epeas::aem1392x_get_apm_error(pDev);
                pData->apm_accumulated_error.byte |= apm_err->byte;
            }
        }
    }

    static void aem_isr(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
    {
        k_work_submit(&get_data_from(cb)->aem_work);
    }

    std::expected<void, error_t> aem1392x_start_energy_tracking(const struct device *device, energy_tracking_config_t energy_cfg)
    {
        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        if (data->apm_tracking_enabled)
            return std::unexpected(-EALREADY);
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        if (!cfg->irq_gpio.port)
            return std::unexpected(-ENODEV);
        if (!device_is_ready(cfg->irq_gpio.port))
            return std::unexpected(-ENODEV);

        error_t err = aem1392x_set_apm_accumulation_period(device, energy_cfg.period);
        if (err < 0) return std::unexpected(err);
        err = aem1392x_configure_apm(device, energy_cfg.win, energy_cfg.mode);
        if (err < 0) return std::unexpected(err);

        data->apm_src1 = {.factor_alpha = energy_cfg.src1_alpha_factor};
        data->apm_src2 = {.factor_alpha = energy_cfg.src2_alpha_factor};
        data->apm_load = {.factor_alpha = energy_cfg.load_alpha_factor};
        data->apm_5v = {};
        data->apm_tracking_enabled = true;

        err = gpio_pin_configure_dt(&cfg->irq_gpio, GPIO_INPUT);
        if (err < 0) {
            LOG_ERR("Failed to configure IRQ pin (err %d)", err);
            return std::unexpected(err);
        }

        k_work_init(&data->aem_work, aem_work_handler);

        err = gpio_pin_interrupt_configure_dt(&cfg->irq_gpio, GPIO_INT_EDGE_TO_ACTIVE);
        gpio_init_callback(&data->aem_cb_data, aem_isr, BIT(cfg->irq_gpio.pin));
        err = gpio_add_callback(cfg->irq_gpio.port, &data->aem_cb_data);
        if (err < 0)
        {
            LOG_ERR("aem13921_irq cb: %d (%s)", err, strerror(err));
            return std::unexpected(err);
        }
        irq_event_t irq;
        irq.set_apm_done(true);
        irq.set_apm_error(true);
        aem1392x_configure_irq(device, irq);
        return {};
    }

    std::expected<void, error_t> aem1392x_stop_energy_tracking(const struct device *device)
    {
        const epeas::aem1392x_config *cfg = (const epeas::aem1392x_config *)device->config;
        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        int ret = gpio_pin_interrupt_configure_dt(&cfg->irq_gpio, GPIO_DISCONNECTED);
        ret = gpio_remove_callback_dt(&cfg->irq_gpio, &data->aem_cb_data);
        data->apm_tracking_enabled = false;
        irq_event_t irq;
        irq.set_apm_done(false);
        irq.set_apm_error(false);
        aem1392x_configure_irq(device, irq);
        return {};
    }

    std::expected<collected_energy_t, apm_error_t> aem1392x_get_collected_energy_src1(const struct device *device, bool reset)
    {
        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        auto r = data->apm_src1.energy_sum;
        auto periods = data->apm_5v.periods_accumulated;
        apm_error_t e{};
        e.bits.src1_invalid = data->apm_accumulated_error.bits.src1_invalid;
        e.bits.src1_overflow = data->apm_accumulated_error.bits.src1_overflow;
        if (reset) 
        {
            data->apm_src1 = {};
            data->apm_accumulated_error.bits.src1_invalid = false;
            data->apm_accumulated_error.bits.src1_overflow = false;
        }
        if (e.byte)
            return std::unexpected(e);
        return collected_energy_t{r, periods};
    }

    std::expected<collected_raw_energy_t, apm_error_t> aem1392x_get_collected_apm_src1_raw(const struct device *device, bool reset)
    {
        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        auto r = data->apm_src1.raw_sum;
        auto periods = data->apm_5v.periods_accumulated;
        apm_error_t e{};
        e.bits.src1_invalid = data->apm_accumulated_error.bits.src1_invalid;
        e.bits.src1_overflow = data->apm_accumulated_error.bits.src1_overflow;
        if (reset) 
        {
            data->apm_src1 = {};
            data->apm_accumulated_error.bits.src1_invalid = false;
            data->apm_accumulated_error.bits.src1_overflow = false;
        }
        if (e.byte)
            return std::unexpected(e);
        return collected_raw_energy_t{r, periods};
    }

    std::expected<collected_energy_t, apm_error_t> aem1392x_get_collected_energy_src2(const struct device *device, bool reset)
    {
        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        auto r = data->apm_src2.energy_sum;
        auto periods = data->apm_5v.periods_accumulated;
        apm_error_t e{};
        e.bits.src2_invalid = data->apm_accumulated_error.bits.src2_invalid;
        e.bits.src2_overflow = data->apm_accumulated_error.bits.src2_overflow;
        if (reset) 
        {
            data->apm_src2 = {};
            data->apm_accumulated_error.bits.src2_invalid = false;
            data->apm_accumulated_error.bits.src2_overflow = false;
        }
        if (e.byte)
            return std::unexpected(e);
        return collected_energy_t{r, periods};
    }

    std::expected<collected_raw_energy_t, apm_error_t> aem1392x_get_collected_apm_src2_raw(const struct device *device, bool reset)
    {
        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        auto r = data->apm_src2.raw_sum;
        auto periods = data->apm_5v.periods_accumulated;
        apm_error_t e{};
        e.bits.src2_invalid = data->apm_accumulated_error.bits.src2_invalid;
        e.bits.src2_overflow = data->apm_accumulated_error.bits.src2_overflow;
        if (reset) 
        {
            data->apm_src2 = {};
            data->apm_accumulated_error.bits.src2_invalid = false;
            data->apm_accumulated_error.bits.src2_overflow = false;
        }
        if (e.byte)
            return std::unexpected(e);
        return collected_raw_energy_t{r, periods};
    }

    std::expected<collected_energy_t, apm_error_t> aem1392x_get_collected_energy_load(const struct device *device, bool reset)
    {
        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        auto r = data->apm_load.energy_sum;
        auto periods = data->apm_5v.periods_accumulated;
        apm_error_t e{};
        e.bits.load_invalid = data->apm_accumulated_error.bits.load_invalid;
        e.bits.load_overflow = data->apm_accumulated_error.bits.load_overflow;
        if (reset) 
        {
            data->apm_load = {};
            data->apm_accumulated_error.bits.load_invalid = false;
            data->apm_accumulated_error.bits.load_overflow = false;
        }
        if (e.byte)
            return std::unexpected(e);
        return collected_energy_t{r, periods};
    }

    std::expected<collected_raw_energy_t, apm_error_t> aem1392x_get_collected_apm_load_raw(const struct device *device, bool reset)
    {
        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        auto r = data->apm_load.raw_sum;
        auto periods = data->apm_5v.periods_accumulated;
        apm_error_t e{};
        e.bits.load_invalid = data->apm_accumulated_error.bits.load_invalid;
        e.bits.load_overflow = data->apm_accumulated_error.bits.load_overflow;
        if (reset) 
        {
            data->apm_load = {};
            data->apm_accumulated_error.bits.load_invalid = false;
            data->apm_accumulated_error.bits.load_overflow = false;
        }
        if (e.byte)
            return std::unexpected(e);
        return collected_raw_energy_t{r, periods};
    }

    std::expected<collected_raw_energy_t, apm_error_t> aem1392x_get_collected_apm_5v_raw(const struct device *device, bool reset)
    {
        epeas::aem1392x_data *data = (epeas::aem1392x_data *)device->data;
        auto r = data->apm_5v.raw_sum;
        auto periods = data->apm_5v.periods_accumulated;
        apm_error_t e{};
        e.bits.ch5v_limited = data->apm_accumulated_error.bits.ch5v_limited;
        if (reset) 
        {
            data->apm_5v = {};
            data->apm_accumulated_error.bits.ch5v_limited = false;
        }
        if (e.byte)
            return std::unexpected(e);
        return collected_raw_energy_t{r, periods};
    }
}

#define AEM1392X_INIT(inst, aem1392x_model)                                                              \
	static struct epeas::aem1392x_data aem1392x_data_##aem1392x_model##_##inst;                          \
	static const struct epeas::aem1392x_config aem1392x_config_##aem1392x_model##_##inst = {             \
		.bus = I2C_DT_SPEC_INST_GET(inst),                                                               \
                .irq_gpio = GPIO_DT_SPEC_INST_GET_OR(inst, irq_gpios, {0}),   \
		.model = epeas::aem1392x_model_t::aem1392x_model,                                                \
	};                                                                                                   \
DEVICE_DT_INST_DEFINE(inst, epeas::aem1392x_init, NULL,		                                             \
			      &aem1392x_data_##aem1392x_model##_##inst,			                                     \
			      &aem1392x_config_##aem1392x_model##_##inst, POST_KERNEL,	                             \
			      CONFIG_SENSOR_INIT_PRIORITY, NULL);


#define DT_DRV_COMPAT epeas_aem13921
DT_INST_FOREACH_STATUS_OKAY_VARGS(AEM1392X_INIT, AEM13921)
#undef DT_DRV_COMPAT
