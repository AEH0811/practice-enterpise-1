
#include <lvgl.h>


#include <TFT_eSPI.h>


#include <XPT2046_Touchscreen.h>

// Touchscreen pins
#define XPT2046_IRQ 36   // T_IRQ
#define XPT2046_MOSI 32  // T_DIN
#define XPT2046_MISO 39  // T_OUT
#define XPT2046_CLK 25   // T_CLK
#define XPT2046_CS 33    // T_CS
#define HV1 22
#define TONE1 27
#define TONE2 1
#define HV2 3
int hv1;
int tone1;
int hv2;
int tone2;
lv_obj_t * btnm1;
lv_obj_t * btnm2;

SPIClass touchscreenSPI = SPIClass(VSPI);
XPT2046_Touchscreen touchscreen(XPT2046_CS, XPT2046_IRQ);

#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 320

// Touchscreen coordinates: (x, y) and pressure (z)
int x, y, z;

#define DRAW_BUF_SIZE (SCREEN_WIDTH * SCREEN_HEIGHT / 10 * (LV_COLOR_DEPTH / 8))
uint32_t draw_buf[DRAW_BUF_SIZE / 4];

// If logging is enabled, it will inform the user about what is happening in the library
void log_print(lv_log_level_t level, const char * buf) {
  LV_UNUSED(level);
  Serial.println(buf);
  Serial.flush();
}
static void event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = (lv_obj_t *)lv_event_get_target(e);
    if (code == LV_EVENT_VALUE_CHANGED)
    {
        uint32_t id = lv_buttonmatrix_get_selected_button(obj);
        uint32_t choice = id + 1; //to make choice the actual value of the output (could also be done by getting the text inside the button but this seemed more practical)
        
        if(obj==btnm1)
        {
          if(choice == 1)
          {
            hv1 = 0;
            tone1 = 1 ;
          }
          else if(choice == 2)
          {
            hv1 = 0;
            tone1 = 0;
          }
          else if(choice == 3)
          {
            hv1 = 1;
            tone1 = 0;

          }
          else if(choice == 4)
          {
            hv1 = 1;
            tone1 = 1;
          }
          digitalWrite(HV1, hv1);
        digitalWrite(TONE1, tone1);


        }

        else if(obj==btnm2)
        {
          if(choice == 1)
          {
            hv2 = 0;
            tone2 = 1 ;
          }
          else if(choice == 2)
          {
            hv2 = 0;
            tone2 = 0;
          }
          else if(choice == 3)
          {
            hv2 = 1;
            tone2 = 0;

          }
          else if(choice == 4)
          {
            hv2 = 1;
            tone2 = 1;
          }
        digitalWrite(TONE2, tone2);
        digitalWrite(HV2, hv2);


        }
        
      
        
           }
    
}

// Get the Touchscreen data
void touchscreen_read(lv_indev_t * indev, lv_indev_data_t * data) {
  // Checks if Touchscreen was touched, and prints X, Y and Pressure (Z)
  if(touchscreen.tirqTouched() && touchscreen.touched()) {
    // Get Touchscreen points
    TS_Point p = touchscreen.getPoint();
    // Calibrate Touchscreen points with map function to the correct width and height
    x = map(p.x, 200, 3700, 1, SCREEN_WIDTH);
    y = map(p.y, 240, 3800, 1, SCREEN_HEIGHT);
    z = p.z;

    data->state = LV_INDEV_STATE_PRESSED;

    // Set the coordinates
    data->point.x = x;
    data->point.y = y;

    
  }
  else {
    data->state = LV_INDEV_STATE_RELEASED;
  }
}




void lv_create_main_gui(void) {
  // Create a text label aligned center on top ("Input 1 to output:")
  lv_obj_t * text_label = lv_label_create(lv_screen_active());
  lv_label_set_long_mode(text_label, LV_LABEL_LONG_WRAP);    // Breaks the long lines
  lv_label_set_text(text_label, "Input 1 to output:");
  lv_obj_set_width(text_label, 150);    // Set smaller width to make the lines wrap
  lv_obj_set_style_text_align(text_label, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_align(text_label, LV_ALIGN_CENTER, 0, -90);

  
  lv_obj_t * text_label2 = lv_label_create(lv_screen_active());
  lv_label_set_long_mode(text_label2, LV_LABEL_LONG_WRAP);    // Breaks the long lines
  lv_label_set_text(text_label2, "Input 2 to output:");
  lv_obj_set_width(text_label2, 150);    // Set smaller width to make the lines wrap
  lv_obj_set_style_text_align(text_label2, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_align(text_label2, LV_ALIGN_CENTER, 0, 30);

static lv_style_t style_bg;
    lv_style_init(&style_bg);
    lv_style_set_pad_all(&style_bg, 0);
    lv_style_set_pad_gap(&style_bg, 0);
    lv_style_set_clip_corner(&style_bg, true);
    lv_style_set_radius(&style_bg, LV_RADIUS_CIRCLE);
    lv_style_set_border_width(&style_bg, 0);
    static lv_style_t style_btn;
    lv_style_init(&style_btn);
    lv_style_set_radius(&style_btn, 0);
    lv_style_set_border_width(&style_btn, 1);
    lv_style_set_border_opa(&style_btn, LV_OPA_50);
    lv_style_set_border_color(&style_btn, lv_palette_main(LV_PALETTE_GREY));
    lv_style_set_border_side(&style_btn, LV_BORDER_SIDE_INTERNAL);
    lv_style_set_radius(&style_btn, 0);
    
    static const char * map1[] = { "1", "2", "3", "4", ""};
          btnm1 = lv_buttonmatrix_create(lv_screen_active());
    lv_buttonmatrix_set_map(btnm1, map1);
    lv_obj_add_style(btnm1, &style_bg, 0);
    lv_obj_add_style(btnm1, &style_btn, LV_PART_ITEMS);
   
    lv_obj_set_size(btnm1, 225, 35);
    /*Allow selecting on one number at time*/
    lv_buttonmatrix_set_button_ctrl_all(btnm1, LV_BUTTONMATRIX_CTRL_CHECKABLE);
    
    lv_buttonmatrix_clear_button_ctrl(btnm1, 6, LV_BUTTONMATRIX_CTRL_CHECKABLE);
    lv_buttonmatrix_set_one_checked(btnm1, true);
    lv_buttonmatrix_set_button_ctrl(btnm1, 0, LV_BUTTONMATRIX_CTRL_CHECKED);
    lv_obj_align(btnm1, LV_ALIGN_CENTER, 0, -50);
    lv_obj_add_event_cb(btnm1, event_handler, LV_EVENT_ALL, NULL);


    static lv_style_t style_bg2;
    lv_style_init(&style_bg2);
    lv_style_set_pad_all(&style_bg2, 0);
    lv_style_set_pad_gap(&style_bg2, 0);
    lv_style_set_clip_corner(&style_bg2, true);
    lv_style_set_radius(&style_bg2, LV_RADIUS_CIRCLE);
    lv_style_set_border_width(&style_bg2, 0);
    static lv_style_t style_btn2;
    lv_style_init(&style_btn2);
    lv_style_set_radius(&style_btn2, 0);
    lv_style_set_border_width(&style_btn2, 1);
    lv_style_set_border_opa(&style_btn2, LV_OPA_50);
    lv_style_set_border_color(&style_btn2, lv_palette_main(LV_PALETTE_GREY));
    lv_style_set_border_side(&style_btn2, LV_BORDER_SIDE_INTERNAL);
    lv_style_set_radius(&style_btn2, 0);
    
    static const char * map2[] = { "1", "2", "3", "4", ""};
            btnm2 = lv_buttonmatrix_create(lv_screen_active());
    lv_buttonmatrix_set_map(btnm2, map2);
    lv_obj_add_style(btnm2, &style_bg, 0);
    lv_obj_add_style(btnm2, &style_btn, LV_PART_ITEMS);
   
    lv_obj_set_size(btnm2, 225, 35);
    /*Allow selecting on one number at time*/
    lv_buttonmatrix_set_button_ctrl_all(btnm2, LV_BUTTONMATRIX_CTRL_CHECKABLE);
    
    lv_buttonmatrix_clear_button_ctrl(btnm2, 6, LV_BUTTONMATRIX_CTRL_CHECKABLE);
    lv_buttonmatrix_set_one_checked(btnm2, true);
    lv_buttonmatrix_set_button_ctrl(btnm2, 0, LV_BUTTONMATRIX_CTRL_CHECKED);
    lv_obj_align(btnm2, LV_ALIGN_CENTER, 0, 70);
    lv_obj_add_event_cb(btnm2, event_handler, LV_EVENT_ALL, NULL);

}

void setup() {
  Serial.end();
  pinMode(1, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(22, OUTPUT);
  pinMode(27, OUTPUT);
  
  // Start LVGL
  lv_init();
  // Register print function for debugging
  lv_log_register_print_cb(log_print);

  // Start the SPI for the touchscreen and init the touchscreen
  touchscreenSPI.begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
  touchscreen.begin(touchscreenSPI);
  // Set the Touchscreen rotation in landscape mode
  // Note: in some displays, the touchscreen might be upside down, so you might need to set the rotation to 0: touchscreen.setRotation(0);
  touchscreen.setRotation(2);

  // Create a display object
  lv_display_t * disp;
  // Initialize the TFT display using the TFT_eSPI library
  disp = lv_tft_espi_create(SCREEN_WIDTH, SCREEN_HEIGHT, draw_buf, sizeof(draw_buf));
  lv_display_set_rotation(disp, LV_DISPLAY_ROTATION_270);
    
  // Initialize an LVGL input device object (Touchscreen)
  lv_indev_t * indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  // Set the callback function to read Touchscreen input
  lv_indev_set_read_cb(indev, touchscreen_read);

  // Function to draw the GUI (text, buttons)
  lv_create_main_gui();
}

void loop() 
{
  
  lv_task_handler();  // let the GUI do its work
  lv_tick_inc(5);     // tell LVGL how much time has passed
  delay(5);
  

  }
  
