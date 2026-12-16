#pragma once
#include <Arduino.h>

class Button
{
private:
	uint8_t _pin;
	int _buttonState = HIGH;
	int _lastReading = HIGH;
	unsigned long _lastDebounceTime = 0;
	unsigned long _debounceDelay;

public:
	Button(uint8_t pin, unsigned long debounceDelay = 50)
	{
		_pin = pin;
		_debounceDelay = debounceDelay;
	}

	void begin()
	{
		pinMode(_pin, INPUT_PULLUP);
	}

	bool isPressed()
	{
		bool pressed = false;
		int reading = digitalRead(_pin);

		if (reading != _lastReading)
		{
			_lastDebounceTime = millis();
		}

		if ((millis() - _lastDebounceTime) > _debounceDelay)
		{
			if (reading != _buttonState)
			{
				_buttonState = reading;

				if (_buttonState == LOW)
				{
					pressed = true;
				}
			}
		}

		_lastReading = reading;
		return pressed;
	}
};