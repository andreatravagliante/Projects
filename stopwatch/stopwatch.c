#include "pico/stdlib.h" // Functions for sleep_ms, gpio, ...

// Segment pins
#define SEG_A 19
#define SEG_B 18
#define SEG_C 17
#define SEG_D 16
#define SEG_E 15
#define SEG_F 14
#define SEG_G 13
#define SEG_DP 20
#define DIGIT1 9
#define DIGIT2 10
#define DIGIT3 11
#define DIGIT4 12


// Define button
#define BSTART 21
#define BRESTART 22
#define BSTOP 6 

const uint8_t digits[10] = {
    0b0111111,0b0000110,0b1011011,0b1001111,0b1100110,
    0b1101101,0b1111101,0b0000111,0b1111111,0b1101111
};

void set_segments(uint8_t pattern, bool dp) {
    gpio_put(SEG_A, !(pattern & 0b0000001));
    gpio_put(SEG_B, !(pattern & 0b0000010));
    gpio_put(SEG_C, !(pattern & 0b0000100));
    gpio_put(SEG_D, !(pattern & 0b0001000));
    gpio_put(SEG_E, !(pattern & 0b0010000));
    gpio_put(SEG_F, !(pattern & 0b0100000));
    gpio_put(SEG_G, !(pattern & 0b1000000));
    gpio_put(SEG_DP, !dp);
}

void display_digit(int value, int position, bool show_dp) {
    set_segments(digits[value], (show_dp && position == 2)); // DP after 2nd digit to show XX.X%
    gpio_put(DIGIT1, position == 1);
    gpio_put(DIGIT2, position == 2);
    gpio_put(DIGIT3, position == 3);
    gpio_put(DIGIT4, position == 4);
    sleep_us(2000);
    gpio_put(DIGIT1, 0);
    gpio_put(DIGIT2, 0);
    gpio_put(DIGIT3, 0);
    gpio_put(DIGIT4, 0);
}

int main() {
    stdio_init_all();
    int64_t counter = 0;
    int running = 0;
    absolute_time_t last_time = get_absolute_time();

    // Init segments & digits
    int segment_pins[] = {SEG_A,SEG_B,SEG_C,SEG_D,SEG_E,SEG_F,SEG_G,SEG_DP};
    for (int i=0; i<8; i++) { gpio_init(segment_pins[i]); gpio_set_dir(segment_pins[i], GPIO_OUT); }
    int digit_pins[] = {DIGIT1,DIGIT2,DIGIT3,DIGIT4};
    for (int i=0; i<4; i++) { gpio_init(digit_pins[i]); gpio_set_dir(digit_pins[i], GPIO_OUT); }


    gpio_init(BSTART); gpio_init(BRESTART); gpio_init(BSTOP);
    gpio_set_dir(BSTART, GPIO_IN); gpio_set_dir(BRESTART, GPIO_IN); gpio_set_dir(BSTOP, GPIO_IN); 
    gpio_pull_down(BSTART);gpio_pull_down(BRESTART);gpio_pull_down(BSTOP);

    while (1) {
	if(gpio_get(BSTART)) running = 1;


	if(gpio_get(BSTOP)) running = 0;
	if(gpio_get(BRESTART)) {
		counter = 0;
		running = 0;
		
	}
	
	if(running) {
		counter += elapsed;
	} 
	
	int seconds = (counter / 1000) % 60;
	int minutes = (counter / 60000);


	int d1 = minutes / 10;
	int d2 = minutes % 10;
	int d3 = seconds / 10;
	int d4 = seconds % 10;

        display_digit(d1, 1, false);
        display_digit(d2, 2, false);
        display_digit(d3, 3, true);  // Show decimal point after d3 -> XX.X
        display_digit(d4, 4, false);

	sleep_ms(10);
    }
}




