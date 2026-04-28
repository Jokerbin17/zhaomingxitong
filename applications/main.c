#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>
#include <string.h>
#include <stdio.h>


typedef struct
{
    const char *name;
    rt_uint8_t data[32];
} hz16_t;

static const hz16_t g_hz16_table[] =
{
    {"模",{0x10,0x10,0xD0,0xFF,0x90,0x14,0xE4,0xAF,0xA4,0xA4,0xA4,0xAF,0xE4,0x04,0x00,0x00,
          0x04,0x03,0x00,0xFF,0x00,0x89,0x4B,0x2A,0x1A,0x0E,0x1A,0x2A,0x4B,0x88,0x80,0x00}},
    {"式",{0x10,0x10,0x90,0x90,0x90,0x90,0x90,0x10,0x10,0xFF,0x10,0x10,0x11,0x16,0x10,0x00,
          0x00,0x20,0x60,0x20,0x3F,0x10,0x10,0x10,0x00,0x03,0x0C,0x10,0x20,0x40,0xF8,0x00}},
    {"自",{0x00,0x00,0x00,0xF8,0x88,0x8C,0x8A,0x89,0x88,0x88,0x88,0xF8,0x00,0x00,0x00,0x00,
          0x00,0x00,0x00,0xFF,0x44,0x44,0x44,0x44,0x44,0x44,0x44,0xFF,0x00,0x00,0x00,0x00}},
    {"动",{0x40,0x44,0xC4,0x44,0x44,0x44,0x40,0x10,0x10,0xFF,0x10,0x10,0x10,0xF0,0x00,0x00,
          0x10,0x3C,0x13,0x10,0x14,0xB8,0x40,0x30,0x0E,0x01,0x40,0x80,0x40,0x3F,0x00,0x00}},
    {"手",{0x00,0x00,0x24,0x24,0x24,0x24,0x24,0xFC,0x22,0x22,0x22,0x23,0x22,0x00,0x00,0x00,
          0x02,0x02,0x02,0x02,0x02,0x42,0x82,0x7F,0x02,0x02,0x02,0x02,0x02,0x02,0x02,0x00}},
    {"有",{0x04,0x04,0x04,0x84,0xE4,0x3C,0x27,0x24,0x24,0x24,0x24,0xE4,0x04,0x04,0x04,0x00,
          0x04,0x02,0x01,0x00,0xFF,0x09,0x09,0x09,0x09,0x49,0x89,0x7F,0x00,0x00,0x00,0x00}},
    {"人",{0x00,0x00,0x00,0x00,0x00,0x00,0xC0,0x3F,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
          0x80,0x40,0x20,0x10,0x0C,0x03,0x00,0x00,0x00,0x03,0x0C,0x10,0x20,0x40,0x80,0x00}},
    {"无",{0x00,0x40,0x42,0x42,0x42,0xC2,0x7E,0x42,0xC2,0x42,0x42,0x42,0x40,0x40,0x00,0x00,
          0x80,0x40,0x20,0x10,0x0C,0x03,0x00,0x00,0x3F,0x40,0x40,0x40,0x40,0x70,0x00,0x00}},
    {"灯",{0x80,0x70,0x00,0xFF,0x20,0x10,0x04,0x04,0x04,0x04,0xFC,0x04,0x04,0x04,0x04,0x00,
          0x80,0x60,0x18,0x07,0x08,0x30,0x00,0x00,0x40,0x80,0x7F,0x00,0x00,0x00,0x00,0x00}},
    {"状",{0x00,0x08,0x30,0x00,0xFF,0x20,0x20,0x20,0x20,0xFF,0x20,0x20,0x22,0x2C,0x20,0x00,
          0x04,0x04,0x02,0x01,0xFF,0x80,0x40,0x30,0x0E,0x01,0x06,0x18,0x20,0x40,0x80,0x00}},
    {"态",{0x00,0x04,0x84,0x84,0x44,0x24,0x54,0x8F,0x14,0x24,0x44,0x84,0x84,0x04,0x00,0x00,
          0x41,0x39,0x00,0x00,0x3C,0x40,0x40,0x42,0x4C,0x40,0x40,0x70,0x04,0x09,0x31,0x00}},
    {"开",{0x80,0x82,0x82,0x82,0xFE,0x82,0x82,0x82,0x82,0x82,0xFE,0x82,0x82,0x82,0x80,0x00,
          0x00,0x80,0x40,0x30,0x0F,0x00,0x00,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x00,0x00}},
    {"关",{0x00,0x00,0x10,0x11,0x16,0x10,0x10,0xF0,0x10,0x10,0x14,0x13,0x10,0x00,0x00,0x00,
          0x81,0x81,0x41,0x41,0x21,0x11,0x0D,0x03,0x0D,0x11,0x21,0x41,0x41,0x81,0x81,0x00}},
    {"光",{0x40,0x40,0x42,0x44,0x58,0xC0,0x40,0x7F,0x40,0xC0,0x50,0x48,0x46,0x40,0x40,0x00,
          0x80,0x80,0x40,0x20,0x18,0x07,0x00,0x00,0x00,0x3F,0x40,0x40,0x40,0x40,0x78,0x00}},
    {"照",{0x00,0xFE,0x42,0x42,0x42,0xFE,0x00,0x42,0xA2,0x9E,0x82,0xA2,0xC2,0xBE,0x00,0x00,
          0x80,0x6F,0x08,0x08,0x28,0xCF,0x00,0x00,0x2F,0xC8,0x08,0x08,0x28,0xCF,0x00,0x00}},
    {"值",{0x00,0x80,0x60,0xF8,0x07,0x04,0xE4,0xA4,0xA4,0xBF,0xA4,0xA4,0xE4,0x04,0x00,0x00,
          0x01,0x00,0x00,0xFF,0x40,0x40,0x7F,0x4A,0x4A,0x4A,0x4A,0x4A,0x7F,0x40,0x40,0x00}},
    {"体",{0x00,0x80,0x60,0xF8,0x07,0x10,0x10,0x10,0xD0,0xFF,0xD0,0x10,0x10,0x10,0x00,0x00,
          0x01,0x00,0x00,0xFF,0x10,0x08,0x04,0x0B,0x08,0xFF,0x08,0x0B,0x04,0x08,0x10,0x00}},
    {"阈",{0x00,0xF8,0x01,0x22,0xA0,0xA2,0xA2,0x22,0xFE,0x22,0xAA,0x32,0x02,0xFE,0x00,0x00,
          0x00,0xFF,0x00,0x10,0x13,0x0A,0x4B,0x20,0x17,0x0C,0x13,0x38,0x80,0xFF,0x00,0x00}},

};

#define HZ16_COUNT   (sizeof(g_hz16_table) / sizeof(g_hz16_table[0]))



typedef struct
{
    char name;
    rt_uint8_t data[16];
} num8x16_t;

static const num8x16_t g_num8x16_table[] =
{
    {'0',{0x00,0xE0,0x10,0x08,0x08,0x10,0xE0,0x00,0x00,0x0F,0x10,0x20,0x20,0x10,0x0F,0x00}},
    {'1',{0x00,0x00,0x10,0x10,0xF8,0x00,0x00,0x00,0x00,0x00,0x20,0x20,0x3F,0x20,0x20,0x00}},
    {'2',{0x00,0x70,0x08,0x08,0x08,0x08,0xF0,0x00,0x00,0x30,0x28,0x24,0x22,0x21,0x30,0x00}},
    {'3',{0x00,0x30,0x08,0x08,0x08,0x88,0x70,0x00,0x00,0x18,0x20,0x21,0x21,0x22,0x1C,0x00}},
    {'4',{0x00,0x00,0x80,0x40,0x30,0xF8,0x00,0x00,0x00,0x06,0x05,0x24,0x24,0x3F,0x24,0x24}},
    {'5',{0x00,0xF8,0x88,0x88,0x88,0x08,0x08,0x00,0x00,0x19,0x20,0x20,0x20,0x11,0x0E,0x00}},
    {'6',{0x00,0xE0,0x10,0x88,0x88,0x90,0x00,0x00,0x00,0x0F,0x11,0x20,0x20,0x20,0x1F,0x00}},
    {'7',{0x00,0x18,0x08,0x08,0x88,0x68,0x18,0x00,0x00,0x00,0x00,0x3E,0x01,0x00,0x00,0x00}},
    {'8',{0x00,0x70,0x88,0x08,0x08,0x88,0x70,0x00,0x00,0x1C,0x22,0x21,0x21,0x22,0x1C,0x00}},
    {'9',{0x00,0xF0,0x08,0x08,0x08,0x10,0xE0,0x00,0x00,0x01,0x12,0x22,0x22,0x11,0x0F,0x00}},
};

#define NUM8X16_COUNT   (sizeof(g_num8x16_table) / sizeof(g_num8x16_table[0]))




/* =========================================================
 * 引脚定义
 * ========================================================= */
#define PIR_PIN                 GET_PIN(A, 11)   /* HC-SR501 */
#define LED_PIN                 GET_PIN(A, 15)   /* LED 改为 PA15 */
#define KEY1_PIN                GET_PIN(B, 5)    /* 手动开关灯 */
#define KEY2_PIN                GET_PIN(B, 7)    /* 调阈值 / 长按回自动 */
#define BUZZER_PIN              GET_PIN(B, 8)    /* 蜂鸣器 */

/* =========================================================
 * ADC 配置
 * ========================================================= */
#define LDR_ADC_DEV_NAME        "adc1"
#define LDR_ADC_CHANNEL         0               /* PA0 -> ADC1_IN0 */

/* =========================================================
 * OLED 配置（SSD1306 I2C）
 * ========================================================= */
#define OLED_I2C_BUS_NAME       "i2c2"
#define OLED_ADDR               0x3C
#define OLED_WIDTH              128
#define OLED_HEIGHT             64

/* =========================================================
 * 电平定义（按常见模块配置，若实际相反再改）
 * ========================================================= */
#define LED_ON_LEVEL            PIN_HIGH
#define LED_OFF_LEVEL           PIN_LOW

#define BUZZER_ON_LEVEL         PIN_LOW
#define BUZZER_OFF_LEVEL        PIN_HIGH

#define KEY_PRESSED_LEVEL       PIN_LOW
#define KEY_RELEASE_LEVEL       PIN_HIGH


#define PIR_WARMUP_MS           5000   /* 上电预热 5s */


/* 光敏模块是否“越暗 ADC 越小”
 * 常见模块有两种，若逻辑反了，把 1 改成 0
 */
#define LDR_DARK_WHEN_ADC_LOW   0

/* =========================================================
 * 系统状态
 * ========================================================= */
typedef enum
{
    MODE_AUTO = 0,
    MODE_MANUAL
} lamp_mode_t;

typedef struct
{
    rt_uint8_t  human;              /* 0:无人 1:有人 */
    rt_uint16_t light_raw;          /* ADC 原始值 */
    rt_uint16_t dark_threshold;     /* 天黑阈值 */
    rt_uint8_t  is_dark;            /* 0:亮 1:暗 */

    lamp_mode_t mode;               /* 自动/手动 */
    rt_uint8_t  manual_led_on;      /* 手动模式目标灯状态 */
    rt_uint8_t  led_on;             /* 当前灯状态 */

    rt_uint8_t  threshold_index;    /* 阈值档位 */
} app_state_t;

static app_state_t g_state;
static struct rt_mutex g_state_lock;
static rt_adc_device_t g_adc_dev = RT_NULL;
static struct rt_i2c_bus_device *g_i2c_bus = RT_NULL;

/* 阈值表，可按实际调整 */
static const rt_uint16_t g_threshold_table[] =
{
    600, 900, 1200, 1500, 1800, 2100, 2400, 2700, 3000
};

#define THRESHOLD_LEVEL_COUNT   (sizeof(g_threshold_table)/sizeof(g_threshold_table[0]))

/* OLED 显存 */
static rt_uint8_t g_oled_buf[OLED_WIDTH * OLED_HEIGHT / 8];

/* =========================================================
 * 工具函数
 * ========================================================= */
static void buzzer_beep(rt_uint32_t ms)
{
    rt_pin_write(BUZZER_PIN, BUZZER_ON_LEVEL);
    rt_thread_mdelay(ms);
    rt_pin_write(BUZZER_PIN, BUZZER_OFF_LEVEL);
}

static rt_uint8_t key_is_pressed(rt_base_t pin)
{
    return (rt_pin_read(pin) == KEY_PRESSED_LEVEL) ? 1 : 0;
}

static rt_uint8_t pir_is_human(void)
{
    return (rt_pin_read(PIR_PIN) == PIN_HIGH) ? 1 : 0;
}

static rt_uint8_t light_is_dark(rt_uint16_t adc, rt_uint16_t threshold)
{
#if LDR_DARK_WHEN_ADC_LOW
    return (adc <= threshold) ? 1 : 0;
#else
    return (adc >= threshold) ? 1 : 0;
#endif
}

static void app_set_threshold_by_index(rt_uint8_t index)
{
    if (index >= THRESHOLD_LEVEL_COUNT)
        index = 0;

    g_state.threshold_index = index;
    g_state.dark_threshold = g_threshold_table[index];
}

/* =========================================================
 * SSD1306 底层
 * ========================================================= */
static rt_err_t oled_i2c_send(rt_uint8_t control, const rt_uint8_t *data, rt_size_t len)
{
    rt_uint8_t pack[17];
    rt_size_t offset = 0;
    rt_size_t send_len;

    if (g_i2c_bus == RT_NULL) return -RT_ERROR;

    while (offset < len)
    {
        send_len = (len - offset > 16) ? 16 : (len - offset);
        pack[0] = control;
        memcpy(&pack[1], &data[offset], send_len);

        if (rt_i2c_master_send(g_i2c_bus, OLED_ADDR, RT_I2C_WR, pack, send_len + 1) != (send_len + 1))
        {
            return -RT_ERROR;
        }
        offset += send_len;
    }

    return RT_EOK;
}

static rt_err_t oled_write_cmd(rt_uint8_t cmd)
{
    return oled_i2c_send(0x00, &cmd, 1);
}

static rt_err_t oled_write_data(const rt_uint8_t *data, rt_size_t len)
{
    return oled_i2c_send(0x40, data, len);
}

static void oled_clear_buffer(void)
{
    memset(g_oled_buf, 0x00, sizeof(g_oled_buf));
}

static void oled_draw_pixel(rt_uint8_t x, rt_uint8_t y, rt_uint8_t color)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT) return;

    if (color)
        g_oled_buf[x + (y / 8) * OLED_WIDTH] |= (1 << (y % 8));
    else
        g_oled_buf[x + (y / 8) * OLED_WIDTH] &= ~(1 << (y % 8));
}

/* =========================================================
 * 极简 5x7 ASCII 字库（只保留用到的字符）
 * ========================================================= */
static const rt_uint8_t* font5x7_get(char c)
{
    static const rt_uint8_t sp[5]  = {0x00,0x00,0x00,0x00,0x00};
    static const rt_uint8_t cl[5]  = {0x00,0x36,0x36,0x00,0x00};

    static const rt_uint8_t n0[5]  = {0x3E,0x51,0x49,0x45,0x3E};
    static const rt_uint8_t n1[5]  = {0x00,0x42,0x7F,0x40,0x00};
    static const rt_uint8_t n2[5]  = {0x42,0x61,0x51,0x49,0x46};
    static const rt_uint8_t n3[5]  = {0x21,0x41,0x45,0x4B,0x31};
    static const rt_uint8_t n4[5]  = {0x18,0x14,0x12,0x7F,0x10};
    static const rt_uint8_t n5[5]  = {0x27,0x45,0x45,0x45,0x39};
    static const rt_uint8_t n6[5]  = {0x3C,0x4A,0x49,0x49,0x30};
    static const rt_uint8_t n7[5]  = {0x01,0x71,0x09,0x05,0x03};
    static const rt_uint8_t n8[5]  = {0x36,0x49,0x49,0x49,0x36};
    static const rt_uint8_t n9[5]  = {0x06,0x49,0x49,0x29,0x1E};

    static const rt_uint8_t A[5]   = {0x7E,0x11,0x11,0x11,0x7E};
    static const rt_uint8_t D[5]   = {0x7F,0x41,0x41,0x22,0x1C};
    static const rt_uint8_t E[5]   = {0x7F,0x49,0x49,0x49,0x41};
    static const rt_uint8_t F[5]   = {0x7F,0x09,0x09,0x09,0x01};
    static const rt_uint8_t H[5]   = {0x7F,0x08,0x08,0x08,0x7F};
    static const rt_uint8_t I[5]   = {0x00,0x41,0x7F,0x41,0x00};
    static const rt_uint8_t L[5]   = {0x7F,0x40,0x40,0x40,0x40};
    static const rt_uint8_t M[5]   = {0x7F,0x02,0x0C,0x02,0x7F};
    static const rt_uint8_t N[5]   = {0x7F,0x04,0x08,0x10,0x7F};
    static const rt_uint8_t O[5]   = {0x3E,0x41,0x41,0x41,0x3E};
    static const rt_uint8_t P[5]   = {0x7F,0x09,0x09,0x09,0x06};
    static const rt_uint8_t R[5]   = {0x7F,0x09,0x19,0x29,0x46};
    static const rt_uint8_t T[5]   = {0x01,0x01,0x7F,0x01,0x01};
    static const rt_uint8_t U[5]   = {0x3F,0x40,0x40,0x40,0x3F};
    static const rt_uint8_t Y[5]   = {0x03,0x04,0x78,0x04,0x03};

    switch (c)
    {
    case ' ': return sp;
    case ':': return cl;
    case '0': return n0;
    case '1': return n1;
    case '2': return n2;
    case '3': return n3;
    case '4': return n4;
    case '5': return n5;
    case '6': return n6;
    case '7': return n7;
    case '8': return n8;
    case '9': return n9;
    case 'A': return A;
    case 'D': return D;
    case 'E': return E;
    case 'F': return F;
    case 'H': return H;
    case 'I': return I;
    case 'L': return L;
    case 'M': return M;
    case 'N': return N;
    case 'O': return O;
    case 'P': return P;
    case 'R': return R;
    case 'T': return T;
    case 'U': return U;
    case 'Y': return Y;
    default:  return sp;
    }
}

static const rt_uint8_t font8x16_num[10][16] =
{
    {0x00,0xF0,0xF8,0x1C,0x0C,0x0C,0x1C,0xF8,0xF0,0x00,0x00,0x0F,0x1F,0x38,0x30,0x30},
    {0x00,0x10,0x18,0xFC,0xFC,0x00,0x00,0x00,0x00,0x30,0x30,0x3F,0x3F,0x30,0x30,0x00},
    {0x00,0x38,0x3C,0x0C,0x8C,0xCC,0x7C,0x38,0x00,0x38,0x3C,0x36,0x33,0x31,0x30,0x00},
    {0x00,0x18,0x1C,0x4C,0x4C,0xFC,0xB8,0x00,0x00,0x18,0x38,0x30,0x30,0x3F,0x1F,0x00},
    {0x00,0x80,0xE0,0x70,0x38,0xFC,0xFC,0x00,0x00,0x07,0x07,0x06,0x06,0x3F,0x3F,0x06},
    {0x00,0xFC,0xFC,0x4C,0x4C,0xCC,0x8C,0x00,0x00,0x18,0x38,0x30,0x30,0x3F,0x1F,0x00},
    {0x00,0xF0,0xF8,0x4C,0x4C,0xDC,0x98,0x00,0x00,0x0F,0x1F,0x31,0x30,0x3F,0x1F,0x00},
    {0x00,0x0C,0x0C,0x8C,0xEC,0x7C,0x1C,0x00,0x00,0x00,0x3C,0x3F,0x03,0x00,0x00,0x00},
    {0x00,0xB8,0xFC,0x4C,0x4C,0xFC,0xB8,0x00,0x00,0x1D,0x3F,0x32,0x32,0x3F,0x1D,0x00},
    {0x00,0x78,0xFC,0x8C,0x8C,0xFC,0xF8,0x00,0x00,0x18,0x39,0x31,0x31,0x1F,0x0F,0x00}
};

static const rt_uint8_t font8x16_colon[16] =
{
    0x00,0x00,0x00,0x00,0x00,0x30,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x03,0x03,0x00
};


static void oled_draw_char_8x16(rt_uint8_t x, rt_uint8_t y, char c)
{
    int col, bit;
    const rt_uint8_t *mat = RT_NULL;

    if (c >= '0' && c <= '9')
    {
        mat = font8x16_num[c - '0'];
    }
    else if (c == ':')
    {
        mat = font8x16_colon;
    }
    else
    {
        return;
    }

    for (col = 0; col < 8; col++)
    {
        rt_uint8_t upper = mat[col];
        rt_uint8_t lower = mat[col + 8];

        for (bit = 0; bit < 8; bit++)
        {
            if (upper & (1 << bit))
                oled_draw_pixel(x + col, y + bit, 1);

            if (lower & (1 << bit))
                oled_draw_pixel(x + col, y + 8 + bit, 1);
        }
    }
}

static void oled_draw_string_8x16(rt_uint8_t x, rt_uint8_t y, const char *str)
{
    while (*str)
    {
        oled_draw_char_8x16(x, y, *str);
        x += 8;
        str++;
        if (x > OLED_WIDTH - 8) break;
    }
}

static const rt_uint8_t* num8x16_get(char c)
{
    int i;
    for (i = 0; i < NUM8X16_COUNT; i++)
    {
        if (g_num8x16_table[i].name == c)
            return g_num8x16_table[i].data;
    }
    return RT_NULL;
}

static void oled_draw_num8x16(rt_uint8_t x, rt_uint8_t y, char c)
{
    int col, bit;
    const rt_uint8_t *mat = num8x16_get(c);

    if (mat == RT_NULL) return;

    for (col = 0; col < 8; col++)
    {
        rt_uint8_t upper = mat[col];
        rt_uint8_t lower = mat[col + 8];

        for (bit = 0; bit < 8; bit++)
        {
            if (upper & (1 << bit))
                oled_draw_pixel(x + col, y + bit, 1);

            if (lower & (1 << bit))
                oled_draw_pixel(x + col, y + 8 + bit, 1);
        }
    }
}

static void oled_draw_numstr8x16(rt_uint8_t x, rt_uint8_t y, const char *str)
{
    while (*str)
    {
        if (*str >= '0' && *str <= '9')
        {
            oled_draw_num8x16(x, y, *str);
            x += 8;
        }
        else if (*str == ' ')
        {
            x += 8;
        }
        else
        {
            x += 6;
        }

        str++;
        if (x > OLED_WIDTH - 8) break;
    }
}




static void oled_draw_char_5x7(rt_uint8_t x, rt_uint8_t y, char c)
{
    const rt_uint8_t *font = font5x7_get(c);
    int col, row;

    for (col = 0; col < 5; col++)
    {
        for (row = 0; row < 7; row++)
        {
            if (font[col] & (1 << row))
            {
                oled_draw_pixel(x + col, y + row, 1);
            }
        }
    }
}

static void oled_draw_string(rt_uint8_t x, rt_uint8_t y, const char *str)
{
    while (*str)
    {
        oled_draw_char_5x7(x, y, *str);
        x += 6;
        str++;
        if (x > (OLED_WIDTH - 6)) break;
    }
}


static const rt_uint8_t* hz16_get(const char *name)
{
    int i;
    for (i = 0; i < HZ16_COUNT; i++)
    {
        if (strcmp(g_hz16_table[i].name, name) == 0)
            return g_hz16_table[i].data;
    }
    return RT_NULL;
}

/* 适配你现在这种格式：
 * 前16字节 = 上半部分8行，每字节对应1列
 * 后16字节 = 下半部分8行，每字节对应1列
 */
static void oled_draw_hz16(rt_uint8_t x, rt_uint8_t y, const rt_uint8_t *mat)
{
    int col, bit;

    if (mat == RT_NULL) return;

    for (col = 0; col < 16; col++)
    {
        rt_uint8_t upper = mat[col];
        rt_uint8_t lower = mat[col + 16];

        for (bit = 0; bit < 8; bit++)
        {
            if (upper & (1 << bit))
                oled_draw_pixel(x + col, y + bit, 1);

            if (lower & (1 << bit))
                oled_draw_pixel(x + col, y + 8 + bit, 1);
        }
    }
}

static void oled_draw_hz16_2(rt_uint8_t x, rt_uint8_t y, const char *hz1, const char *hz2)
{
    oled_draw_hz16(x, y, hz16_get(hz1));
    oled_draw_hz16(x + 16, y, hz16_get(hz2));
}






static rt_err_t oled_update(void)
{
    rt_uint8_t page;

    for (page = 0; page < 8; page++)
    {
        if (oled_write_cmd(0xB0 + page) != RT_EOK) return -RT_ERROR;
        if (oled_write_cmd(0x00) != RT_EOK) return -RT_ERROR;
        if (oled_write_cmd(0x10) != RT_EOK) return -RT_ERROR;
        if (oled_write_data(&g_oled_buf[page * OLED_WIDTH], OLED_WIDTH) != RT_EOK) return -RT_ERROR;
    }
    return RT_EOK;
}

static rt_err_t oled_init(void)
{
    rt_thread_mdelay(100);

    if (oled_write_cmd(0xAE) != RT_EOK) return -RT_ERROR;
    oled_write_cmd(0x20); oled_write_cmd(0x10);
    oled_write_cmd(0xB0);
    oled_write_cmd(0xC8);
    oled_write_cmd(0x00);
    oled_write_cmd(0x10);
    oled_write_cmd(0x40);
    oled_write_cmd(0x81); oled_write_cmd(0x7F);
    oled_write_cmd(0xA1);
    oled_write_cmd(0xA6);
    oled_write_cmd(0xA8); oled_write_cmd(0x3F);
    oled_write_cmd(0xA4);
    oled_write_cmd(0xD3); oled_write_cmd(0x00);
    oled_write_cmd(0xD5); oled_write_cmd(0x80);
    oled_write_cmd(0xD9); oled_write_cmd(0xF1);
    oled_write_cmd(0xDA); oled_write_cmd(0x12);
    oled_write_cmd(0xDB); oled_write_cmd(0x20);
    oled_write_cmd(0x8D); oled_write_cmd(0x14);
    oled_write_cmd(0xAF);

    oled_clear_buffer();
    oled_update();
    return RT_EOK;
}

/* =========================================================
 * 按键功能
 * ========================================================= */
static void handle_key1_pressed(void)
{
    rt_mutex_take(&g_state_lock, RT_WAITING_FOREVER);

    g_state.mode = MODE_MANUAL;
    g_state.manual_led_on = !g_state.manual_led_on;

    rt_mutex_release(&g_state_lock);

    rt_kprintf("[KEY1] manual led toggle\r\n");
}

static void handle_key2_short_pressed(void)
{
    rt_mutex_take(&g_state_lock, RT_WAITING_FOREVER);

    g_state.threshold_index++;
    if (g_state.threshold_index >= THRESHOLD_LEVEL_COUNT)
        g_state.threshold_index = 0;

    g_state.dark_threshold = g_threshold_table[g_state.threshold_index];

    rt_mutex_release(&g_state_lock);

    buzzer_beep(20);
    rt_thread_mdelay(30);
    buzzer_beep(20);

    rt_kprintf("[KEY2] dark_threshold = %d\r\n", g_state.dark_threshold);
}

static void handle_key2_long_pressed(void)
{
    rt_mutex_take(&g_state_lock, RT_WAITING_FOREVER);
    g_state.mode = MODE_AUTO;
    rt_mutex_release(&g_state_lock);

    buzzer_beep(80);
    rt_kprintf("[KEY2 LONG] switch to AUTO mode\r\n");
}

/* =========================================================
 * 采集线程
 * ========================================================= */
static void sensor_thread_entry(void *parameter)
{
    rt_uint8_t last_key1 = 0;
    rt_uint8_t last_key2 = 0;
    rt_tick_t key2_press_tick = 0;

    rt_uint16_t raw_adc = 0;
    rt_uint32_t filt_adc = 0;
    rt_uint8_t first_sample = 1;

    rt_tick_t boot_tick = rt_tick_get();

    while (1)
    {
        rt_uint8_t pir_raw;
        rt_uint8_t human_valid;
        rt_uint8_t key1_now, key2_now;
        rt_tick_t now_tick = rt_tick_get();
        rt_uint32_t boot_ms = (now_tick - boot_tick) * 1000 / RT_TICK_PER_SECOND;

        /* 1) 读取 PIR 原始值 */
        pir_raw = pir_is_human();

        /* 2) 预热阶段忽略，预热后直接跟随 PIR */
        if (boot_ms < PIR_WARMUP_MS)
        {
            human_valid = 0;
        }
        else
        {
            human_valid = pir_raw;
        }

        /* 3) 读取 ADC */
        raw_adc = (rt_uint16_t)rt_adc_read(g_adc_dev, LDR_ADC_CHANNEL);

        if (first_sample)
        {
            filt_adc = raw_adc;
            first_sample = 0;
        }
        else
        {
            filt_adc = (filt_adc * 3 + raw_adc) / 4;
        }

        /* 4) 更新共享状态 */
        rt_mutex_take(&g_state_lock, RT_WAITING_FOREVER);
        g_state.human = human_valid;
        g_state.light_raw = (rt_uint16_t)filt_adc;
        g_state.is_dark = light_is_dark(g_state.light_raw, g_state.dark_threshold);
        rt_mutex_release(&g_state_lock);

        /* 5) 按键扫描 */
        key1_now = key_is_pressed(KEY1_PIN);
        key2_now = key_is_pressed(KEY2_PIN);

        if (key1_now && !last_key1)
        {
            handle_key1_pressed();
        }

        if (key2_now && !last_key2)
        {
            key2_press_tick = rt_tick_get();
        }
        else if ((!key2_now) && last_key2)
        {
            rt_tick_t dur_tick = rt_tick_get() - key2_press_tick;
            rt_uint32_t dur_ms = dur_tick * 1000 / RT_TICK_PER_SECOND;

            if (dur_ms >= 1200)
                handle_key2_long_pressed();
            else
                handle_key2_short_pressed();
        }

        last_key1 = key1_now;
        last_key2 = key2_now;

        rt_thread_mdelay(50);
    }
}

/* =========================================================
 * 控制线程
 * ========================================================= */
static void control_thread_entry(void *parameter)
{
    while (1)
    {
        rt_uint8_t target_led_on;
        lamp_mode_t current_mode;

        rt_mutex_take(&g_state_lock, RT_WAITING_FOREVER);

        current_mode = g_state.mode;

        if (g_state.mode == MODE_AUTO)
        {
            target_led_on = (g_state.is_dark && g_state.human) ? 1 : 0;
        }
        else
        {
            target_led_on = g_state.manual_led_on ? 1 : 0;
        }

        g_state.led_on = target_led_on;

        rt_mutex_release(&g_state_lock);

        /* LED 始终按目标状态控制 */
        rt_pin_write(LED_PIN, target_led_on ? LED_ON_LEVEL : LED_OFF_LEVEL);

        /* 蜂鸣器只在自动模式下跟随灯，手动模式下关闭 */
        if (current_mode == MODE_AUTO)
        {
            rt_pin_write(BUZZER_PIN, target_led_on ? BUZZER_ON_LEVEL : BUZZER_OFF_LEVEL);
        }
        else
        {
            rt_pin_write(BUZZER_PIN, BUZZER_OFF_LEVEL);
        }

        rt_thread_mdelay(20);
    }
}
/* =========================================================
 * 显示线程
 * ========================================================= */
static void display_thread_entry(void *parameter)
{
    char num_buf[8];
    rt_uint8_t page = 0;
    rt_uint8_t cnt = 0;

    while (1)
    {
        app_state_t s;

        rt_mutex_take(&g_state_lock, RT_WAITING_FOREVER);
        s = g_state;
        rt_mutex_release(&g_state_lock);

        oled_clear_buffer();

        /* 第1行：模式 */
        oled_draw_hz16_2(0, 0, "模", "式");
        oled_draw_char_5x7(34, 4, ':');
        if (s.mode == MODE_AUTO)
            oled_draw_hz16_2(44, 0, "自", "动");
        else
            oled_draw_hz16_2(44, 0, "手", "动");

        /* 第2行：人体 */
        oled_draw_hz16_2(0, 16, "人", "体");
        oled_draw_char_5x7(34, 20, ':');
        if (s.human)
            oled_draw_hz16_2(44, 16, "有", "人");
        else
            oled_draw_hz16_2(44, 16, "无", "人");

        /* 第3行：灯光 */
        oled_draw_hz16_2(0, 32, "灯", "光");
        oled_draw_char_5x7(34, 36, ':');
        if (s.led_on)
            oled_draw_hz16(44, 32, hz16_get("开"));
        else
            oled_draw_hz16(44, 32, hz16_get("关"));

        /* 第4行：双屏切换 */
        if (page == 0)
        {
            oled_draw_hz16_2(0, 48, "光", "照");
            oled_draw_hz16(32, 48, hz16_get("值"));
            oled_draw_char_5x7(50, 52, ':');
            rt_snprintf(num_buf, sizeof(num_buf), "%4d", s.light_raw);
            oled_draw_numstr8x16(64, 48, num_buf);
        }
        else
        {
            oled_draw_hz16(0, 48, hz16_get("阈"));
            oled_draw_hz16(16, 48, hz16_get("值"));
            oled_draw_char_5x7(34, 52, ':');
            rt_snprintf(num_buf, sizeof(num_buf), "%4d", s.dark_threshold);
            oled_draw_numstr8x16(48, 48, num_buf);
        }

        oled_update();
        rt_thread_mdelay(200);

        cnt++;
        if (cnt >= 10)   /* 约2秒翻页一次 */
        {
            cnt = 0;
            page = !page;
        }
    }
}

/* =========================================================
 * 硬件初始化
 * ========================================================= */
static int app_hardware_init(void)
{
    rt_pin_mode(PIR_PIN, PIN_MODE_INPUT);

    rt_pin_mode(LED_PIN, PIN_MODE_OUTPUT);
    rt_pin_write(LED_PIN, LED_OFF_LEVEL);

    rt_pin_mode(BUZZER_PIN, PIN_MODE_OUTPUT);
    rt_pin_write(BUZZER_PIN, BUZZER_OFF_LEVEL);

    rt_pin_mode(KEY1_PIN, PIN_MODE_INPUT_PULLUP);
    rt_pin_mode(KEY2_PIN, PIN_MODE_INPUT_PULLUP);

    g_adc_dev = (rt_adc_device_t)rt_device_find(LDR_ADC_DEV_NAME);
    if (g_adc_dev == RT_NULL)
    {
        rt_kprintf("ERROR: cannot find %s\r\n", LDR_ADC_DEV_NAME);
        return -1;
    }
    rt_adc_enable(g_adc_dev, LDR_ADC_CHANNEL);

    g_i2c_bus = rt_i2c_bus_device_find(OLED_I2C_BUS_NAME);
    if (g_i2c_bus == RT_NULL)
    {
        rt_kprintf("ERROR: cannot find %s\r\n", OLED_I2C_BUS_NAME);
        return -1;
    }

    rt_mutex_init(&g_state_lock, "state", RT_IPC_FLAG_PRIO);

    memset(&g_state, 0, sizeof(g_state));
    g_state.mode = MODE_AUTO;
    g_state.manual_led_on = 0;
    app_set_threshold_by_index(3);   /* 默认 1500 */

    if (oled_init() != RT_EOK)
    {
        rt_kprintf("ERROR: oled init failed\r\n");
        return -1;
    }

    rt_kprintf("hardware init ok\r\n");
    return 0;
}

/* =========================================================
 * 主函数
 * ========================================================= */
int main(void)
{
    rt_thread_t tid_sensor = RT_NULL;
    rt_thread_t tid_ctrl   = RT_NULL;
    rt_thread_t tid_disp   = RT_NULL;

    if (app_hardware_init() != 0)
    {
        rt_kprintf("app init failed\r\n");
        return -1;
    }

    tid_sensor = rt_thread_create("sense",
                                  sensor_thread_entry, RT_NULL,
                                  1536, 18, 10);
    if (tid_sensor != RT_NULL)
        rt_thread_startup(tid_sensor);

    tid_ctrl = rt_thread_create("ctrl",
                                control_thread_entry, RT_NULL,
                                1024, 19, 10);
    if (tid_ctrl != RT_NULL)
        rt_thread_startup(tid_ctrl);

    tid_disp = rt_thread_create("disp",
                                display_thread_entry, RT_NULL,
                                2048, 20, 20);
    if (tid_disp != RT_NULL)
        rt_thread_startup(tid_disp);

    rt_kprintf("smart lighting system started\r\n");
    return 0;
}
