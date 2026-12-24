/* USER CODE BEGIN Includes */
#include "goertzel.h"
#include "nrzi.h"
#include "bitsync.h"
/* USER CODE END Includes */

/* USER CODE BEGIN PV */
#define BLOCK_SIZE   256
#define BUF_SIZE     (BLOCK_SIZE * 2)
#define TONE_LEN     (BLOCK_SIZE - GOERTZEL_WIN + 1)

volatile uint16_t adc_buf[BUF_SIZE];
volatile uint8_t  half_ready = 0;   /* 1 = first half, 2 = second half */

static tone_t  tone_history[TONE_LEN];
static int32_t power_history[TONE_LEN];

static int16_t         dc_bias;
static bitsync_state_t bitsync_state;
static nrzi_state_t    nrzi_state;

/* simple DCD gate w/ hysteresis, folds into dcd.c later */
#define DCD_ON_THRESHOLD   3000
#define DCD_OFF_THRESHOLD  1500
static uint8_t dcd_active = 0;

static uint8_t   bit_shift_reg = 0;   /* debug: last 8 recovered bits */
/* USER CODE END PV */

/* USER CODE BEGIN 4 */
static void process_half_buffer(const uint16_t *half_ptr)
{
    goertzel_process_block(half_ptr, BLOCK_SIZE, dc_bias,
                            tone_history, power_history);

    for (uint16_t n = 0; n < TONE_LEN; n++) {
        /* DCD hysteresis gate */
        if (!dcd_active && power_history[n] > DCD_ON_THRESHOLD) {
            dcd_active = 1;
            nrzi_init(&nrzi_state);      /* fresh reference on carrier acquire */
            bitsync_init(&bitsync_state);
        } else if (dcd_active && power_history[n] < DCD_OFF_THRESHOLD) {
            dcd_active = 0;
        }

        if (!dcd_active) {
            continue;   /* nothing to decode on noise floor */
        }

        tone_t bit_tone;
        if (bitsync_step(&bitsync_state, tone_history[n], &bit_tone)) {
            uint8_t bit = nrzi_decode_bit(&nrzi_state, bit_tone);
            bit_shift_reg = (bit_shift_reg >> 1) | (bit << 7);
            /* TODO: feed bit into hdlc.c flag detector / bit-unstuffer
             * once that module exists. For now, debug-visualize: */
            uart_putc(bit ? '1' : '0');
        }
    }
}
/* USER CODE END 4 */

int main(void)
{
    /* ... CubeMX-generated clock/GPIO init, kept as-is ... */

    /* USER CODE BEGIN 2 */
    adc_calibrate_and_enable();
    dma_init();
    /* prime dc_bias from a first, pre-signal capture */
    while (!half_ready);
    dc_bias = goertzel_estimate_bias((const uint16_t *)&adc_buf[0], BLOCK_SIZE);
    half_ready = 0;

    nrzi_init(&nrzi_state);
    bitsync_init(&bitsync_state);
    timer_start_sample_clock();   /* starts the 9600 Hz TRGO driving the ADC */
    /* USER CODE END 2 */

    while (1) {
        /* USER CODE BEGIN 3 */
        if (half_ready == 1) {
            half_ready = 0;
            process_half_buffer((const uint16_t *)&adc_buf[0]);
        } else if (half_ready == 2) {
            half_ready = 0;
            process_half_buffer((const uint16_t *)&adc_buf[BLOCK_SIZE]);
        }
        /* USER CODE END 3 */
    }
}
