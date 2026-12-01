#pragma once
#include <inttypes.h>
#include <CUtils.h>

namespace Config
{
	// Версия структуры конфигурации
	static constexpr uint8_t CFG_VERSION = 4;

	// Смещение начала блока с конфигом, в страницах
	static constexpr uint16_t NOR_PAGE_OFFSET = 0;

	// Кол-во страниц, выделенных под настройки для поочередной записи
	static constexpr uint16_t NOR_PAGE_COUNT = 16;

	structpack config_body_t
	{
		structpack
		{
			bool maintenance = true;	// Режим настройки
			uint16_t base_id = 0x01A0;	// Базовый CAN ID
			uint16_t vref = 3300;		// Опорное напряжение ADC, мВ
			int16_t correction = 0;		// Коррекция ADC измерений, 0.01%

			uint8_t _fill[32 - 7];
		} system;
		
		structpack
		{
			bool enable = true;
			bool invert = false;
			int16_t offset = 0;
		} rack1;
		structpack
		{
			bool enable = true;
			bool invert = true;
			int16_t offset = 0;
		} rack2;
	};
};

#include "ConfigCore.h"
