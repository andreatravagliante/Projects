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

// Define LEDs
#define REDLED 8
#define GREENLED 7


// Define buttons
#define B1 1
#define B2 0
#define B3 21
#define B4 22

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
    


    gpio_init(REDLED);
    gpio_set_dir(REDLED, true); 
    gpio_put(REDLED, 1);
    gpio_init(GREENLED);
    gpio_set_dir(GREENLED, true);
    // Init segments
    int segment_pins[] = {SEG_A,SEG_B,SEG_C,SEG_D,SEG_E,SEG_F,SEG_G,SEG_DP};
    for (int i=0; i<8; i++) {
        gpio_init(segment_pins[i]);
        gpio_set_dir(segment_pins[i], true);
    }

    // Init digit pins
    int digit_pins[] = {DIGIT1,DIGIT2,DIGIT3,DIGIT4};
    for (int i=0; i<4; i++) {
        gpio_init(digit_pins[i]);
        gpio_set_dir(digit_pins[i], true);
    }

    // Init buttons with internal pull-up
    int buttons[] = {B1, B2, B3, B4};
    for(int i=0; i<4; i++) {
	gpio_init(buttons[i]);
    	gpio_set_dir(buttons[i], false);
    	gpio_pull_up(buttons[i]);
    }
    int left_digit = 0;
    int left_middle_digit = 0;
    int right_middle_digit = 0;
    int right_digit = 0;

    bool B1_last_state = gpio_get(B1);
    bool B2_last_state = gpio_get(B2);
    bool B3_last_state = gpio_get(B3);
    bool B4_last_state = gpio_get(B4);
    while (1) {
        bool B1_current_state = gpio_get(B1);
        bool B2_current_state = gpio_get(B2);
        bool B3_current_state = gpio_get(B3);
        bool B4_current_state = gpio_get(B4);


        // Detect button press (falling edge)
        if (B1_last_state && !B1_current_state) {
            left_digit = (left_digit + 1) % 10; // Increment 0-9
        }
        B1_last_state = B1_current_state;

	if (B2_last_state && !B2_current_state) {
            left_middle_digit = (left_middle_digit + 1) % 10; // Increment 0-9
        }
        B2_last_state = B2_current_state;

	if (B3_last_state && !B3_current_state) {
            right_middle_digit = (right_middle_digit + 1) % 10; // Increment 0-9
        }
        B3_last_state = B3_current_state;

	if (B4_last_state && !B4_current_state) {
            right_digit = (right_digit + 1) % 10; // Increment 0-9
        }
        B4_last_state = B4_current_state;
        

	//passcode
	if((left_digit == 4) && (left_middle_digit == 3) && (right_middle_digit == 5) && (right_digit == 0)){
		gpio_put(GREENLED, 1);
		gpio_put(REDLED, 0);
		
	}      
        // Display left digit only (others zero)
        display_digit(left_digit, 1, false);
        display_digit(left_middle_digit, 2, false);
        display_digit(right_middle_digit, 3, false);
        display_digit(right_digit, 4, false);
    }









}




