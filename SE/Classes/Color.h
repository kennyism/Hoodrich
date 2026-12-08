#pragma once

#include <cstdint>

class Color {
	public:
		uint8_t r, g, b, a;

		Color() {
			this->r = 0;
			this->g = 0;
			this->b = 0;
			this->a = 0;
		}

		Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
			this->r = r;
			this->g = g;
			this->b = b;
			this->a = a;
		}
};	