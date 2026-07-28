enum class E22Mode : uint8_t
{
    Normal,
    WakeUp,
    PowerSaving,
    Sleep
};

enum class E22TransmissionMode : uint8_t
{
    Transparent,
    Fixed
};

enum class E22AirRate : uint8_t
{
    Rate300,
    Rate1200,
    Rate2400,
    Rate4800,
    Rate9600,
    Rate19200,
    Rate38400,
    Rate62500
};

enum class E22Power : uint8_t
{
    Max,
    High,
    Medium,
    Low
};

enum class E22RSSIMode : uint8_t
{
    Disabled,
    Enabled
};