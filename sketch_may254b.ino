
//this code for the Micro:Bit. Python codeMake that can be read by the Micro:Bit


menu_state = 0 

def on_forever():
    global menu_state
    # AnalogPin.P8 matches the physical wire
    alarm_state = pins.analog_read_pin(AnalogPin.P8)
    
    if menu_state == 0:
        if alarm_state > 500:
            basic.show_icon(IconNames.NO)
            pins.servo_write_pin(AnalogPin.P5, 90)
        else:
            basic.show_icon(IconNames.HAPPY)
            pins.servo_write_pin(AnalogPin.P5, 0)
    basic.pause(100)

def on_button_pressed_b():
    global menu_state
    menu_state = (menu_state + 1) % 3
    if menu_state == 1: basic.show_string("T:MODE")
    elif menu_state == 2: basic.show_string("H:MODE")
    else: basic.show_string("AUTO")

input.on_button_pressed(Button.B, on_button_pressed_b)
basic.forever(on_forever)