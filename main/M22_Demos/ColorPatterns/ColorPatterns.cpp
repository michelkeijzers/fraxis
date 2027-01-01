// @file ColorPatterns.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ColorPatterns.hpp"
#include "../../M20_Applications/Games/HighscoresRepository.hpp"
#include "../../M20_Applications/ApplicationsManager.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M80_Services/RandomService/IRandomService.hpp"
#include "../../M90_Utilities/String/IStringUtilities.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <string>

using M20::Applications::Application;
using M20::Applications::EApplicationId;
using M20::Applications::IApplication;
using M20::Applications::Send;
using EJoystickId = M30::Types::EJoystickId;
using EJoystickDirection = M30::Types::EJoystickDirection;
using PanelId = M30::Types::ELedPanelId;

namespace M22::ColorPatterns
{
    namespace
    {
        using EDirection = ColorPatterns::EDirection;

        constexpr uint8_t LINE_WIDTH = 20U;
        constexpr uint16_t AUTO_CYCLE_MS_PER_SECOND = 1000U;
        constexpr uint16_t J2_RESET_HOLD_TICKS = 1000U;
        constexpr uint32_t J2_DOUBLE_PRESS_TICKS = 400U;
        constexpr uint8_t MIN_SPEED_PERCENT = 10U;
        constexpr uint8_t MAX_SPEED_PERCENT = 200U;
        constexpr uint8_t SPEED_STEP = 10U;
        constexpr uint8_t MIN_BRIGHTNESS = 10U;
        constexpr uint8_t MAX_BRIGHTNESS = 100U;
        constexpr uint16_t BASE_FRAME_PERIOD_MS = 5000U;

        constexpr std::array<const char*, 11> PATTERN_NAMES{ {
            "Rainbow",
            "Plasma",
            "Ripple",
            "Fire",
            "Matrix Rain",
            "Snake Race",
            "Galaxy",
            "Knight Rider",
            "Stroboscope",
            "Starfield",
            "Bouncing Balls"
        } };

        constexpr std::array<const char*, 7> PALETTE_NAMES{ {
            "Spectrum",
            "Fire",
            "Ocean",
            "Neon",
            "Pastel",
            "Monochrome",
            "Cyberpunk"
        } };

        constexpr std::array<uint8_t, 65> SINE_MAGNITUDE{ {
            0, 3, 6, 9, 12, 16, 19, 22, 25, 28, 31, 34, 37, 40, 43, 46,
            49, 51, 54, 57, 60, 63, 65, 68, 71, 73, 76, 78, 81, 83, 85, 88,
            90, 92, 94, 96, 98, 100, 102, 104, 106, 107, 109, 111, 112, 113,
            115, 116, 117, 118, 120, 121, 122, 122, 123, 124, 125, 125, 126,
            126, 126, 127, 127, 127, 127
        } };

        struct ColorStop
        {
            uint8_t position;
            uint8_t red;
            uint8_t green;
            uint8_t blue;
        };

        struct PaletteDefinition
        {
            const ColorStop* stops;
            uint8_t count;
        };

        constexpr ColorStop SPECTRUM_STOPS[]{
            { 0U, 255U, 0U, 0U },
            { 42U, 255U, 255U, 0U },
            { 85U, 0U, 255U, 0U },
            { 128U, 0U, 255U, 255U },
            { 170U, 0U, 0U, 255U },
            { 213U, 255U, 0U, 255U },
            { 255U, 255U, 0U, 0U }
        };

        constexpr ColorStop FIRE_STOPS[]{
            { 0U, 0U, 0U, 0U },
            { 64U, 128U, 0U, 0U },
            { 128U, 255U, 128U, 0U },
            { 192U, 255U, 255U, 0U },
            { 255U, 255U, 255U, 255U }
        };

        constexpr ColorStop OCEAN_STOPS[]{
            { 0U, 0U, 0U, 64U },
            { 64U, 0U, 64U, 192U },
            { 128U, 0U, 200U, 255U },
            { 192U, 0U, 255U, 200U },
            { 255U, 128U, 255U, 180U }
        };

        constexpr ColorStop NEON_STOPS[]{
            { 0U, 255U, 0U, 255U },
            { 85U, 0U, 255U, 255U },
            { 170U, 160U, 0U, 255U },
            { 213U, 170U, 255U, 0U },
            { 255U, 255U, 0U, 255U }
        };

        constexpr ColorStop PASTEL_STOPS[]{
            { 0U, 255U, 182U, 193U },
            { 64U, 230U, 190U, 255U },
            { 128U, 170U, 240U, 200U },
            { 192U, 255U, 218U, 185U },
            { 255U, 255U, 182U, 193U }
        };

        constexpr ColorStop MONOCHROME_STOPS[]{
            { 0U, 0U, 0U, 0U },
            { 64U, 64U, 64U, 64U },
            { 128U, 128U, 128U, 128U },
            { 255U, 255U, 255U, 255U }
        };

        constexpr ColorStop CYBERPUNK_STOPS[]{
            { 0U, 255U, 255U, 0U },
            { 85U, 96U, 0U, 160U },
            { 170U, 255U, 0U, 128U },
            { 213U, 0U, 128U, 128U },
            { 255U, 255U, 255U, 0U }
        };

        constexpr PaletteDefinition PALETTES[]{
            { SPECTRUM_STOPS, 7U },
            { FIRE_STOPS, 5U },
            { OCEAN_STOPS, 5U },
            { NEON_STOPS, 5U },
            { PASTEL_STOPS, 5U },
            { MONOCHROME_STOPS, 4U },
            { CYBERPUNK_STOPS, 5U }
        };

        struct Rgb
        {
            uint8_t red;
            uint8_t green;
            uint8_t blue;
        };

        struct PixelContext
        {
            uint8_t pattern;
            uint8_t palette;
            uint8_t density;
            uint8_t direction;
            uint32_t frame;
            uint32_t seed;
            uint8_t width;
            uint8_t height;
            const uint8_t* heat;
        };

        std::string FitLine(const std::string& text)
        {
            std::string line = text.substr(0U, LINE_WIDTH);
            line.append(LINE_WIDTH - line.size(), ' ');
            return line;
        }

        uint8_t Hash8(uint32_t value)
        {
            value ^= value >> 16U;
            value *= 0x7FEB352DU;
            value ^= value >> 15U;
            value *= 0x846CA68BU;
            value ^= value >> 16U;
            return static_cast<uint8_t>(value >> 24U);
        }

        uint8_t HashXY(uint8_t x, uint8_t y, uint32_t seed)
        {
            return Hash8(
                seed ^
                (static_cast<uint32_t>(x) * 0x1F1F1F1FU) ^
                (static_cast<uint32_t>(y) * 0x7F4A7C15U) ^
                0x9E3779B9U);
        }

        /// @brief Centered sine: 128 is zero, 255 is +1, 0 is -1.
        uint8_t Sine8(uint8_t angle)
        {
            const uint8_t quadrant = static_cast<uint8_t>(angle >> 6U);
            const uint8_t offset = static_cast<uint8_t>(angle & 63U);
            switch (quadrant)
            {
            case 0U:
                return static_cast<uint8_t>(128U + SINE_MAGNITUDE[offset]);

            case 1U:
                return static_cast<uint8_t>(
                    128U + SINE_MAGNITUDE[64U - offset]);

            case 2U:
                return static_cast<uint8_t>(128U - SINE_MAGNITUDE[offset]);

            default:
                return static_cast<uint8_t>(
                    128U - SINE_MAGNITUDE[64U - offset]);
            }
        }

        uint16_t Isqrt(uint32_t value)
        {
            uint32_t result = 0U;
            uint32_t bit = 1U << 30U;
            while (bit > value)
            {
                bit >>= 2U;
            }
            while (bit != 0U)
            {
                if (value >= result + bit)
                {
                    value -= result + bit;
                    result = (result >> 1U) + bit;
                }
                else
                {
                    result >>= 1U;
                }
                bit >>= 2U;
            }
            return static_cast<uint16_t>(result);
        }

        uint32_t FoldStep(uint32_t position, uint8_t length)
        {
            if (length <= 1U)
            {
                return 0U;
            }
            const uint32_t period = static_cast<uint32_t>(length - 1U) * 2U;
            const uint32_t modulo = position % period;
            return (modulo < length)
                ? modulo
                : (period - modulo);
        }

        uint8_t DensityScale(uint8_t density)
        {
            switch (density)
            {
            case 0U:
                return 2U;
            case 1U:
                return 4U;
            case 2U:
                return 7U;
            default:
                return 12U;
            }
        }

        uint8_t DirectionOffset(uint8_t direction)
        {
            switch (direction)
            {
            case 0U:
                return 0U;
            case 1U:
                return 64U;
            case 2U:
                return 128U;
            default:
                return 192U;
            }
        }

        uint16_t Distance(
            uint8_t x,
            uint8_t y,
            uint8_t width,
            uint8_t height)
        {
            const int32_t dx =
                (static_cast<int32_t>(x) * 2) - (width - 1);
            const int32_t dy =
                (static_cast<int32_t>(y) * 2) - (height - 1);
            return Isqrt(static_cast<uint32_t>(
                (dx * dx) + (dy * dy)));
        }

        Rgb PaletteColor(uint8_t palette, uint8_t index)
        {
            const uint8_t paletteIndex = static_cast<uint8_t>(
                std::min<uint8_t>(palette, static_cast<uint8_t>(6U)));
            const PaletteDefinition& definition = PALETTES[paletteIndex];
            const ColorStop* stops = definition.stops;
            if (index <= stops[0].position)
            {
                return { stops[0].red, stops[0].green, stops[0].blue };
            }
            for (uint8_t stopIndex = 1U;
                 stopIndex < definition.count;
                 stopIndex++)
            {
                const ColorStop& current = stops[stopIndex];
                if (index <= current.position)
                {
                    const ColorStop& previous = stops[stopIndex - 1U];
                    const int32_t span = static_cast<int32_t>(
                        current.position) - previous.position;
                    const int32_t offset = static_cast<int32_t>(index) -
                        previous.position;
                    const int32_t red = previous.red +
                        (((static_cast<int32_t>(current.red) -
                            previous.red) * offset) / span);
                    const int32_t green = previous.green +
                        (((static_cast<int32_t>(current.green) -
                            previous.green) * offset) / span);
                    const int32_t blue = previous.blue +
                        (((static_cast<int32_t>(current.blue) -
                            previous.blue) * offset) / span);
                    return {
                        static_cast<uint8_t>(red),
                        static_cast<uint8_t>(green),
                        static_cast<uint8_t>(blue)
                    };
                }
            }
            const ColorStop& last = stops[definition.count - 1U];
            return { last.red, last.green, last.blue };
        }

        uint8_t RainbowValue(const PixelContext& context, uint8_t x, uint8_t y)
        {
            const uint32_t phase = context.frame * 3U +
                DirectionOffset(context.direction);
            uint32_t coordinate = 0U;
            switch (static_cast<EDirection>(context.direction))
            {
            case EDirection::Reverse:
                coordinate = context.width - 1U - x;
                break;

            case EDirection::Bounce:
                coordinate = FoldStep(x + (context.frame >> 1U),
                    context.width);
                break;

            case EDirection::Radial:
                coordinate = Distance(x, y, context.width, context.height);
                break;

            default:
                coordinate = x;
                break;
            }
            const uint32_t hue =
                (coordinate * DensityScale(context.density)) +
                (static_cast<uint32_t>(y) * context.density) +
                phase;
            return static_cast<uint8_t>(hue & 0xFFU);
        }

        uint8_t PlasmaValue(const PixelContext& context, uint8_t x, uint8_t y)
        {
            const uint32_t offset = DirectionOffset(context.direction);
            const uint32_t phase = (context.frame * 3U) + offset;
            const uint8_t scale = DensityScale(context.density);
            uint8_t px = x;
            uint8_t py = y;

            switch (static_cast<EDirection>(context.direction))
            {
            case EDirection::Reverse:
                px = static_cast<uint8_t>(context.width - 1U - x);
                py = static_cast<uint8_t>(context.height - 1U - y);
                break;

            case EDirection::Bounce:
                px = static_cast<uint8_t>(
                    FoldStep(x + (context.frame >> 2U), context.width));
                py = static_cast<uint8_t>(
                    FoldStep(y + (context.frame >> 3U), context.height));
                break;

            case EDirection::Radial:
            {
                const uint16_t distance =
                    Distance(x, y, context.width, context.height);
                const uint8_t a = Sine8(static_cast<uint8_t>(
                    (distance * scale) + phase));
                const uint8_t b = Sine8(static_cast<uint8_t>(
                    (distance * scale * 2U) - phase));
                const uint8_t c = Sine8(static_cast<uint8_t>(
                    (distance * scale) + (phase >> 1U) + 64U));
                return static_cast<uint8_t>(
                    (static_cast<uint32_t>(a) + b + c) / 3U);
            }

            default:
                break;
            }

            const uint8_t a = Sine8(static_cast<uint8_t>(
                (static_cast<uint32_t>(px) * 2U * scale) + phase));
            const uint8_t b = Sine8(static_cast<uint8_t>(
                (static_cast<uint32_t>(py) * 3U * scale) - phase));
            const uint8_t c = Sine8(static_cast<uint8_t>(
                ((static_cast<uint32_t>(px) + py) * scale) +
                (phase >> 1U) + 32U));
            const uint8_t d = Sine8(static_cast<uint8_t>(
                ((static_cast<uint32_t>(px) * scale) ^
                    (static_cast<uint32_t>(py) * scale)) +
                phase));
            return static_cast<uint8_t>(
                (static_cast<uint32_t>(a) + b + c + d) / 4U);
        }

        uint8_t RippleValue(const PixelContext& context, uint8_t x, uint8_t y)
        {
            const uint8_t scale = static_cast<uint8_t>(
                DensityScale(context.density) + 2U);
            const uint32_t offset = DirectionOffset(context.direction);
            const uint32_t phase = (context.frame * 4U) + offset;
            const int32_t centerX = context.width / 2;
            const int32_t centerY = context.height / 2;

            switch (static_cast<EDirection>(context.direction))
            {
            case EDirection::Reverse:
            {
                const uint16_t distance =
                    Distance(x, y, context.width, context.height);
                return Sine8(static_cast<uint8_t>(
                    (distance * scale) - phase));
            }

            case EDirection::Bounce:
            {
                const int32_t movingCenter = static_cast<int32_t>(
                    FoldStep((context.width / 2U) + (context.frame / 2U),
                        context.width));
                const int32_t dx = static_cast<int32_t>(x) - movingCenter;
                const int32_t dy = static_cast<int32_t>(y) - centerY;
                const uint16_t distance = Isqrt(static_cast<uint32_t>(
                    (dx * dx) + (dy * dy)));
                return Sine8(static_cast<uint8_t>(
                    (distance * scale) + phase));
            }

            case EDirection::Radial:
            {
                const int32_t leftX = context.width / 4;
                const int32_t rightX = static_cast<int32_t>(
                    (static_cast<uint32_t>(context.width) * 3U) / 4U);
                const int32_t dxLeft = static_cast<int32_t>(x) - leftX;
                const int32_t dxRight = static_cast<int32_t>(x) - rightX;
                const int32_t dy = static_cast<int32_t>(y) - centerY;
                const uint16_t leftDistance = Isqrt(static_cast<uint32_t>(
                    (dxLeft * dxLeft) + (dy * dy)));
                const uint16_t rightDistance = Isqrt(static_cast<uint32_t>(
                    (dxRight * dxRight) + (dy * dy)));
                const uint8_t left = Sine8(static_cast<uint8_t>(
                    (leftDistance * scale) - phase));
                const uint8_t right = Sine8(static_cast<uint8_t>(
                    (rightDistance * scale) - phase));
                return static_cast<uint8_t>(
                    std::max<uint8_t>(left, right));
            }

            default:
            {
                const int32_t dx = static_cast<int32_t>(x) - centerX;
                const int32_t dy = static_cast<int32_t>(y) - centerY;
                const uint16_t distance = Isqrt(static_cast<uint32_t>(
                    (dx * dx) + (dy * dy)));
                return Sine8(static_cast<uint8_t>(
                    (distance * scale) + phase));
            }
            }
        }

        uint8_t FireValue(const PixelContext& context, uint8_t x, uint8_t y)
        {
            if (context.heat == nullptr)
            {
                return 0U;
            }
            uint8_t sampleX = x;
            uint8_t sampleY = y;
            switch (static_cast<EDirection>(context.direction))
            {
            case EDirection::Reverse:
                sampleY = static_cast<uint8_t>(context.height - 1U - y);
                break;

            case EDirection::Bounce:
                sampleY = (((context.frame / 16U) & 1U) == 0U)
                    ? static_cast<uint8_t>(context.height - 1U - y)
                    : y;
                break;

            case EDirection::Radial:
            {
                const uint8_t half = static_cast<uint8_t>(context.width / 2U);
                sampleX = (x < half)
                    ? static_cast<uint8_t>(half - 1U - x)
                    : static_cast<uint8_t>(x - half);
                break;
            }

            default:
                break;
            }
            const uint8_t value =
                context.heat[(static_cast<size_t>(sampleY) * context.width) +
                    sampleX];
            return static_cast<uint8_t>(value + DirectionOffset(
                context.direction));
        }

        uint8_t MatrixRainValue(
            const PixelContext& context,
            uint8_t x,
            uint8_t y)
        {
            uint8_t effectiveX = x;
            const auto direction = static_cast<EDirection>(context.direction);
            if (direction == EDirection::Radial)
            {
                effectiveX = (x < static_cast<uint8_t>((context.width + 1U) / 2U))
                    ? x
                    : static_cast<uint8_t>(context.width - 1U - x);
            }
            const uint8_t tail = static_cast<uint8_t>(
                3U + (static_cast<uint8_t>(context.density) * 3U));
            const uint8_t columnSeed =
                Hash8(context.seed + (effectiveX * 37U) + 11U);
            const uint32_t speed = 1U +
                (Hash8(context.seed + (effectiveX * 17U) + 3U) % 3U);
            const uint32_t fall =
                (context.frame * speed) + columnSeed +
                (DirectionOffset(context.direction) / 4U);
            const int32_t head = static_cast<int32_t>(
                fall % static_cast<uint32_t>(context.height + tail)) -
                tail;
            if (head < 0)
            {
                return 0U;
            }

            bool reverseRow = false;
            switch (direction)
            {
            case EDirection::Reverse:
                reverseRow = true;
                break;

            case EDirection::Bounce:
                reverseRow = (effectiveX & 1U) != 0U;
                break;

            default:
                break;
            }
            const int32_t row = reverseRow
                ? static_cast<int32_t>(y)
                : static_cast<int32_t>(context.height - 1U - y);
            const int32_t distance = head - row;
            if ((distance < 0) || (distance >= static_cast<int32_t>(tail)))
            {
                return 0U;
            }
            if (distance == 0)
            {
                return 255U;
            }
            return static_cast<uint8_t>(
                (255U * static_cast<uint32_t>(tail - distance)) /
                static_cast<uint32_t>(tail));
        }

        uint8_t SnakeRaceValue(
            const PixelContext& context,
            uint8_t x,
            uint8_t y)
        {
            const auto direction = static_cast<EDirection>(context.direction);
            uint8_t renderX = x;
            uint8_t renderWidth = context.width;
            if (direction == EDirection::Radial)
            {
                renderX = static_cast<uint8_t>(
                    std::min<uint8_t>(
                        x, static_cast<uint8_t>(context.width - 1U - x)));
                renderWidth = static_cast<uint8_t>((context.width + 1U) / 2U);
            }
            const uint8_t snakeCount = static_cast<uint8_t>(
                2U + context.density);
            const uint8_t tailLength = static_cast<uint8_t>(
                3U + (context.density * 2U));
            const uint32_t directionShift =
                static_cast<uint32_t>(DirectionOffset(context.direction)) * 3U;
            uint8_t best = 0U;

            for (uint8_t snake = 0U; snake < snakeCount; snake++)
            {
                const uint32_t offset = Hash8(
                    context.seed + (snake * 73U) + 5U);
                const uint32_t stepBase =
                    context.frame + offset + (snake * 13U) + directionShift;
                for (uint8_t tail = 0U; tail < tailLength; tail++)
                {
                    if (stepBase < tail)
                    {
                        continue;
                    }
                    const uint32_t pastStep = stepBase - tail;
                    uint32_t pathX = 0U;
                    switch (direction)
                    {
                    case EDirection::Reverse:
                        pathX = renderWidth - 1U - (pastStep % renderWidth);
                        break;

                    case EDirection::Bounce:
                        pathX = FoldStep(pastStep, renderWidth);
                        break;

                    default:
                        pathX = pastStep % renderWidth;
                        break;
                    }
                    const uint32_t pathY = FoldStep(
                        (pastStep * (1U + (snake & 1U))) +
                        (static_cast<uint32_t>(snake) * 3U) + offset,
                        context.height);
                    if ((pathX == renderX) && (pathY == y))
                    {
                        const uint8_t brightness = static_cast<uint8_t>(
                            (255U * (tailLength - tail)) / tailLength);
                        if (brightness > best)
                        {
                            best = brightness;
                        }
                        break;
                    }
                }
            }
            return best;
        }

        uint8_t GalaxyValue(const PixelContext& context, uint8_t x, uint8_t y)
        {
            const uint16_t distance =
                Distance(x, y, context.width, context.height);
            const uint8_t scale = static_cast<uint8_t>(
                DensityScale(context.density) + 1U);
            uint8_t phase = 0U;
            uint8_t angleTerm = static_cast<uint8_t>((x * 3U) + (y * 5U));
            switch (static_cast<EDirection>(context.direction))
            {
            case EDirection::Reverse:
                phase = static_cast<uint8_t>(
                    255U - ((context.frame * 3U) & 0xFFU));
                break;

            case EDirection::Bounce:
                phase = static_cast<uint8_t>(
                    64U + (FoldStep(context.frame, 128U) * 2U));
                break;

            case EDirection::Radial:
                phase = static_cast<uint8_t>(
                    128U + ((context.frame * 3U) & 0xFFU));
                angleTerm = static_cast<uint8_t>(
                    (angleTerm >> 1U) + (distance * 2U));
                break;

            default:
                phase = static_cast<uint8_t>((context.frame * 3U) & 0xFFU);
                break;
            }
            const uint8_t swirl = Sine8(static_cast<uint8_t>(
                angleTerm + (distance * scale) + phase));
            uint8_t value = swirl;

            const uint8_t core = (distance < 24U)
                ? static_cast<uint8_t>(255U - (distance * 8U))
                : static_cast<uint8_t>(0U);
            if (core > value)
            {
                value = core;
            }

            const uint32_t starHash = HashXY(x, y, context.seed);
            if ((starHash & 0x0FU) == 0U)
            {
                const uint8_t twinkle = Sine8(static_cast<uint8_t>(
                    (starHash >> 4U) + (context.frame * 5U)));
                const uint8_t star = static_cast<uint8_t>(
                    std::min<uint32_t>(255U, 150U + (twinkle >> 1U)));
                if (star > value)
                {
                    value = star;
                }
            }
            return value;
        }

        uint8_t KnightRiderValue(
            const PixelContext& context,
            uint8_t x,
            uint8_t y)
        {
            (void)y;
            const int32_t trail = 6 +
                (static_cast<int32_t>(context.density) * 3);
            const int32_t width = context.width;

            switch (static_cast<EDirection>(context.direction))
            {
            case EDirection::Reverse:
            {
                const int32_t head = width - 1 -
                    static_cast<int32_t>(
                        context.frame % static_cast<uint32_t>(width));
                const int32_t distance = (x - head + width) % width;
                return (distance < trail)
                    ? static_cast<uint8_t>(255 -
                        ((distance * 255) / trail))
                    : 0U;
            }

            case EDirection::Bounce:
            {
                const int32_t position = static_cast<int32_t>(
                    FoldStep(
                    context.frame, context.width));
                const int32_t distance = std::abs(
                    static_cast<int32_t>(x) - position);
                return (distance < trail)
                    ? static_cast<uint8_t>(255 -
                        ((distance * 255) / trail))
                    : 0U;
            }

            case EDirection::Radial:
            {
                const int32_t center = (width - 1) / 2;
                const int32_t maxRadius = (width + 1) / 2;
                const int32_t radius = static_cast<int32_t>(
                    FoldStep(context.frame, static_cast<uint8_t>(
                        maxRadius + 1)));
                const int32_t distance = std::abs(
                    std::abs(static_cast<int32_t>(x) - center) - radius);
                return (distance < trail)
                    ? static_cast<uint8_t>(255 -
                        ((distance * 255) / trail))
                    : 0U;
            }

            default:
            {
                const int32_t head = static_cast<int32_t>(
                    context.frame % static_cast<uint32_t>(width));
                const int32_t distance = (head - x + width) % width;
                return (distance < trail)
                    ? static_cast<uint8_t>(255 -
                        ((distance * 255) / trail))
                    : 0U;
            }
            }
        }

        uint8_t StroboscopeValue(
            const PixelContext& context,
            uint8_t x,
            uint8_t y)
        {
            const int32_t interval = 8 -
                (static_cast<int32_t>(context.density) * 2);
            const uint32_t period = static_cast<uint32_t>(interval * 2);
            const uint32_t phase = context.frame % period;
            const uint32_t flashNumber = context.frame / period;
            const uint8_t baseIndex = static_cast<uint8_t>(
                (flashNumber * 53U) & 0xFFU);
            if (phase >= static_cast<uint32_t>(interval))
            {
                return 0U;
            }

            switch (static_cast<EDirection>(context.direction))
            {
            case EDirection::Reverse:
                return static_cast<uint8_t>(200U -
                    ((baseIndex + 200U) & 0x7FU));

            case EDirection::Bounce:
                return static_cast<uint8_t>(
                    128U + (FoldStep(baseIndex, 128U) & 0x7FU));

            case EDirection::Radial:
            {
                const uint16_t distance =
                    Distance(x, y, context.width, context.height);
                const uint16_t maxDistance = Isqrt(static_cast<uint32_t>(
                    ((context.width - 1U) * (context.width - 1U)) +
                    ((context.height - 1U) * (context.height - 1U))));
                const uint32_t radius =
                    ((phase + 1U) * maxDistance) /
                    static_cast<uint32_t>(interval);
                if (distance > radius)
                {
                    return 0U;
                }
                return static_cast<uint8_t>(baseIndex + 90U);
            }

            default:
                return static_cast<uint8_t>(baseIndex + 40U);
            }
        }

        uint8_t StarfieldValue(
            const PixelContext& context,
            uint8_t x,
            uint8_t y)
        {
            const int32_t dx =
                (static_cast<int32_t>(x) * 2) - (context.width - 1);
            const int32_t dy =
                (static_cast<int32_t>(y) * 2) - (context.height - 1);
            const uint16_t distance =
                Distance(x, y, context.width, context.height);
            uint32_t time = 0U;
            switch (static_cast<EDirection>(context.direction))
            {
            case EDirection::Reverse:
                time = 31U - (context.frame % 32U);
                break;

            case EDirection::Bounce:
                time = FoldStep(context.frame + 8U, 32U);
                break;

            case EDirection::Radial:
                time = (context.frame + (distance / 4U)) % 32U;
                break;

            default:
                time = context.frame % 32U;
                break;
            }
            const uint32_t scaleDenominator = 32U + (time * 3U);
            const int32_t baseDx = (dx * 32) /
                static_cast<int32_t>(scaleDenominator);
            const int32_t baseDy = (dy * 32) /
                static_cast<int32_t>(scaleDenominator);
            const uint8_t qx = static_cast<uint8_t>((baseDx + 256) / 4);
            const uint8_t qy = static_cast<uint8_t>((baseDy + 256) / 4);
            const uint32_t starHash = HashXY(qx, qy, context.seed);
            const bool star = ((starHash % 5U) == 0U) ||
                ((qx == 64U) && (qy == 64U));
            if (!star)
            {
                return 0U;
            }
            const uint8_t radialBrightness = static_cast<uint8_t>(
                std::min<int32_t>(255, 90 +
                    (static_cast<int32_t>(distance) * 3)));
            const uint8_t twinkle = Sine8(static_cast<uint8_t>(
                (starHash & 0xFFU) + (context.frame * 4U)));
            const uint8_t starStrength = static_cast<uint8_t>(
                120U + (twinkle >> 1U));
            return static_cast<uint8_t>(
                (static_cast<uint16_t>(radialBrightness) * starStrength) /
                255U);
        }

        uint8_t BouncingBallsValue(
            const PixelContext& context,
            uint8_t x,
            uint8_t y)
        {
            const uint8_t count = static_cast<uint8_t>(
                3U + context.density);
            const int32_t radius = 1 +
                ((context.density >= 2U) ? 1 : 0);
            const uint8_t width = context.width;
            const uint8_t height = context.height;
            const auto direction = static_cast<EDirection>(context.direction);
            uint8_t best = 0U;

            for (uint8_t ball = 0U; ball < count; ball++)
            {
                const uint32_t hash1 = Hash8(
                    context.seed + (ball * 97U) + 17U);
                const uint32_t hash2 = Hash8(
                    context.seed + (ball * 53U) + 71U);
                const uint32_t speedX = 1U + (hash1 % 3U);
                const uint32_t speedY = 1U + (hash2 % 2U);
                int32_t px = 0;
                int32_t py = 0;

                if (direction == EDirection::Radial)
                {
                    const int32_t maxRadius = static_cast<int32_t>(
                        std::max(width, height) / 2U);
                    const int32_t radiusValue = static_cast<int32_t>(
                        FoldStep(
                            (context.frame * (1U + (ball & 1U))) + hash1,
                            static_cast<uint8_t>(maxRadius + 1)));
                    const int32_t centerX = (width - 1) / 2;
                    const int32_t centerY = (height - 1) / 2;
                    const int32_t signX = (hash1 & 1U) != 0U ? 1 : -1;
                    const int32_t signY = (hash2 & 1U) != 0U ? 1 : -1;
                    px = centerX + (signX * radiusValue);
                    py = centerY + ((height > 1U)
                        ? ((signY * radiusValue * (height - 1)) / maxRadius)
                        : 0);
                }
                else
                {
                    const int32_t rawX = static_cast<int32_t>(
                        FoldStep((context.frame * speedX) + hash1, width));
                    const int32_t rawY = static_cast<int32_t>(
                        FoldStep((context.frame * speedY) + hash2, height));
                    switch (direction)
                    {
                    case EDirection::Reverse:
                        px = width - 1 - rawX;
                        py = rawY;
                        break;

                    case EDirection::Bounce:
                        px = rawX;
                        py = height - 1 - rawY;
                        break;

                    default:
                        px = rawX;
                        py = rawY;
                        break;
                    }
                }

                px = std::clamp<int32_t>(px, 0, width - 1);
                py = std::clamp<int32_t>(py, 0, height - 1);
                const int32_t dx = static_cast<int32_t>(x) - px;
                const int32_t dy = static_cast<int32_t>(y) - py;
                if ((dx * dx) + (dy * dy) <= (radius * radius))
                {
                    uint8_t colorIndex = static_cast<uint8_t>(
                        ((ball * 47U) + 90U + (hash1 & 31U)) & 0xFFU);
                    const bool nearWall =
                        (px <= 1) || (px >= width - 2) ||
                        (py <= 1) || (py >= height - 2);
                    if (nearWall)
                    {
                        colorIndex = 255U;
                    }
                    if (colorIndex > best)
                    {
                        best = colorIndex;
                    }
                }
            }
            return best;
        }

        Rgb ComputePixel(const PixelContext& context, uint8_t x, uint8_t y)
        {
            uint8_t index = 0U;
            switch (static_cast<ColorPatterns::EPattern>(context.pattern))
            {
            case ColorPatterns::EPattern::Rainbow:
                index = RainbowValue(context, x, y);
                break;

            case ColorPatterns::EPattern::Plasma:
                index = PlasmaValue(context, x, y);
                break;

            case ColorPatterns::EPattern::Ripple:
                index = RippleValue(context, x, y);
                break;

            case ColorPatterns::EPattern::Fire:
                index = FireValue(context, x, y);
                break;

            case ColorPatterns::EPattern::MatrixRain:
                index = MatrixRainValue(context, x, y);
                break;

            case ColorPatterns::EPattern::SnakeRace:
                index = SnakeRaceValue(context, x, y);
                break;

            case ColorPatterns::EPattern::Galaxy:
                index = GalaxyValue(context, x, y);
                break;

            case ColorPatterns::EPattern::KnightRider:
                index = KnightRiderValue(context, x, y);
                break;

            case ColorPatterns::EPattern::Stroboscope:
                index = StroboscopeValue(context, x, y);
                break;

            case ColorPatterns::EPattern::Starfield:
                index = StarfieldValue(context, x, y);
                break;

            case ColorPatterns::EPattern::BouncingBalls:
                index = BouncingBallsValue(context, x, y);
                break;

            default:
                index = 0U;
                break;
            }
            return PaletteColor(context.palette, index);
        }
    }

    ColorPatterns::ColorPatterns(
        Send& send,
        M80::RandomService::IRandomService& randomService,
        M90::String::IStringUtilities& stringUtilities,
        M20::Games::HighscoresRepository& highscoresRepository)
    :
        Application(
            EApplicationId::ColorPatterns,
            send,
            randomService,
            stringUtilities),
        _highscoresRepository(highscoresRepository),
        _stripHeat{},
        _matrixHeat{},
        _frame(0U),
        _tickCount(0U),
        _frameAccumulator(0U),
        _frameIntervalMs(
            static_cast<uint16_t>(BASE_FRAME_PERIOD_MS / 100U)),
        _autoCycleTicks(0U),
        _j2HoldTicks(0U),
        _lastJ2ReleaseTick(0U),
        _seed(0U),
        _lastFireFrame(0U),
        _pattern(static_cast<uint8_t>(EPattern::Rainbow)),
        _palette(static_cast<uint8_t>(EPalette::Spectrum)),
        _speedPercent(100U),
        _density(static_cast<uint8_t>(EDensity::Medium)),
        _direction(static_cast<uint8_t>(EDirection::Forward)),
        _brightness(MAX_BRIGHTNESS),
        _autoCycleSeconds(0U),
        _paused(false),
        _j2ButtonDown(false),
        _j2LongFired(false),
        _hasJ2Release(false),
        _fireValid(false)
    {
        // No functionality required.
    }

    ColorPatterns::EPattern ColorPatterns::GetPattern() const
    {
        return static_cast<EPattern>(_pattern);
    }

    ColorPatterns::EPalette ColorPatterns::GetPalette() const
    {
        return static_cast<EPalette>(_palette);
    }

    uint8_t ColorPatterns::GetSpeedPercent() const
    {
        return _speedPercent;
    }

    ColorPatterns::EDensity ColorPatterns::GetDensity() const
    {
        return static_cast<EDensity>(_density);
    }

    ColorPatterns::EDirection ColorPatterns::GetDirection() const
    {
        return static_cast<EDirection>(_direction);
    }

    uint8_t ColorPatterns::GetBrightness() const
    {
        return _brightness;
    }

    uint16_t ColorPatterns::GetAutoCycleSeconds() const
    {
        return _autoCycleSeconds;
    }

    bool ColorPatterns::IsPaused() const
    {
        return _paused;
    }

    void ColorPatterns::ApplySettings()
    {
        _pattern = static_cast<uint8_t>(EPattern::Rainbow);
        _palette = static_cast<uint8_t>(EPalette::Spectrum);
        _speedPercent = 100U;
        _density = static_cast<uint8_t>(EDensity::Medium);
        _direction = static_cast<uint8_t>(EDirection::Forward);
        _brightness = MAX_BRIGHTNESS;
        _autoCycleSeconds = 0U;

        const auto applicationId = GetApplicationId();
        if (const auto value =
                _highscoresRepository.GetSetting(
                    applicationId, "Pattern Type");
            value.has_value())
        {
            _pattern = static_cast<uint8_t>(std::clamp<int32_t>(
                value->GetEnumIndex(),
                0,
                static_cast<int32_t>(EPattern::Count) - 1));
        }
        if (const auto value =
                _highscoresRepository.GetSetting(
                    applicationId, "Color Palette");
            value.has_value())
        {
            _palette = static_cast<uint8_t>(std::clamp<int32_t>(
                value->GetEnumIndex(),
                0,
                static_cast<int32_t>(EPalette::Count) - 1));
        }
        if (const auto value =
                _highscoresRepository.GetSetting(
                    applicationId, "Animation Speed");
            value.has_value())
        {
            _speedPercent = static_cast<uint8_t>(std::clamp<int32_t>(
                value->GetInt(),
                MIN_SPEED_PERCENT,
                MAX_SPEED_PERCENT));
        }
        if (const auto value =
                _highscoresRepository.GetSetting(
                    applicationId, "Pattern Density");
            value.has_value())
        {
            _density = static_cast<uint8_t>(std::clamp<int32_t>(
                value->GetEnumIndex(),
                0,
                static_cast<int32_t>(EDensity::Count) - 1));
        }
        if (const auto value =
                _highscoresRepository.GetSetting(
                    applicationId, "Direction");
            value.has_value())
        {
            _direction = static_cast<uint8_t>(std::clamp<int32_t>(
                value->GetEnumIndex(),
                0,
                static_cast<int32_t>(EDirection::Count) - 1));
        }
        if (const auto value =
                _highscoresRepository.GetSetting(
                    applicationId, "Brightness");
            value.has_value())
        {
            _brightness = static_cast<uint8_t>(std::clamp<int32_t>(
                value->GetInt(),
                MIN_BRIGHTNESS,
                MAX_BRIGHTNESS));
        }
        if (const auto value =
                _highscoresRepository.GetSetting(
                    applicationId, "Auto-Cycle");
            value.has_value())
        {
            constexpr std::array<uint16_t, 5> AUTO_CYCLE_SECONDS{
                0U, 5U, 10U, 30U, 60U };
            const uint8_t index = static_cast<uint8_t>(std::clamp<int32_t>(
                value->GetEnumIndex(), 0, 4));
            _autoCycleSeconds = AUTO_CYCLE_SECONDS[index];
        }
        _frameIntervalMs = static_cast<uint16_t>(
            BASE_FRAME_PERIOD_MS /
            static_cast<uint16_t>(_speedPercent));
    }

    void ColorPatterns::ApplyBrightness()
    {
        GetSend().LedStripsBrightness(_brightness);
    }

    void ColorPatterns::UpdateStatusLcd()
    {
        Send& send = GetSend();
        std::string patternLine = "PATTERN: ";
        patternLine += PATTERN_NAMES[
            std::min<uint8_t>(
                _pattern, static_cast<uint8_t>(PATTERN_NAMES.size() - 1U))];
        std::string paletteLine = "PALETTE: ";
        paletteLine += PALETTE_NAMES[
            std::min<uint8_t>(
                _palette, static_cast<uint8_t>(PALETTE_NAMES.size() - 1U))];

        const std::string speedLine =
            "SPEED: " + std::to_string(_speedPercent) +
            "% DENS: " + std::to_string(_density + 1U);

        send.Line(0U, FitLine(patternLine));
        send.Line(1U, FitLine(paletteLine));
        send.Line(2U, FitLine(speedLine));
        send.Line(3U, _paused
            ? std::string(" [PAUSED] J1: Resume")
            : std::string(" [J2-Btn: Randomize]"));
    }

    void ColorPatterns::ResetPatternState()
    {
        _stripHeat.fill(0U);
        _matrixHeat.fill(0U);
        _fireValid = false;
        _lastFireFrame = 0U;
    }

    void ColorPatterns::UpdateFire(
        uint8_t* heat,
        uint8_t width,
        uint8_t height)
    {
        if ((heat == nullptr) || (width == 0U) || (height == 0U))
        {
            return;
        }
        const int32_t densityValue = static_cast<int32_t>(_density);
        const int32_t decay = 30 - (densityValue * 5);
        const int32_t seedBase = 90 + (densityValue * 30);
        for (uint8_t x = 0U; x < width; x++)
        {
            const uint8_t noise = HashXY(
                x,
                0U,
                _seed ^ _frame ^ 0x5A5A5A5AU);
            const int32_t bottom = seedBase +
                static_cast<int32_t>(noise & 0x3FU);
            heat[x] = static_cast<uint8_t>(std::min<int32_t>(255, bottom));
        }
        for (int32_t y = static_cast<int32_t>(height) - 1; y >= 1; y--)
        {
            const size_t row = static_cast<size_t>(y) * width;
            const size_t belowRow = static_cast<size_t>(y - 1) * width;
            for (uint8_t x = 0U; x < width; x++)
            {
                const uint8_t left = heat[belowRow +
                    ((x > 0U) ? (x - 1U) : x)];
                const uint8_t right = heat[belowRow +
                    ((x + 1U < width) ? (x + 1U) : x)];
                const int32_t value =
                    ((static_cast<int32_t>(heat[belowRow + x]) * 2) +
                        left + right) / 4 - decay;
                heat[row + x] = static_cast<uint8_t>(
                    std::max<int32_t>(0, value));
            }
        }
    }

    void ColorPatterns::RenderFrame()
    {
        Send& send = GetSend();
        if ((static_cast<EPattern>(_pattern) == EPattern::Fire) &&
            (!_fireValid || (_lastFireFrame != _frame)))
        {
            UpdateFire(_stripHeat.data(), STRIP_WIDTH, STRIP_HEIGHT);
            UpdateFire(_matrixHeat.data(), MATRIX_SIZE, MATRIX_SIZE);
            _fireValid = true;
            _lastFireFrame = _frame;
        }

        const auto renderPanel =
            [this, &send](
                PanelId panelId,
                uint8_t width,
                uint8_t height,
                const uint8_t* heat)
            {
                PixelContext context{
                    _pattern,
                    _palette,
                    _density,
                    _direction,
                    _frame,
                    _seed,
                    width,
                    height,
                    heat
                };
                for (uint8_t x = 0U; x < width; x++)
                {
                    for (uint8_t y = 0U; y < height; y++)
                    {
                        const Rgb color = ComputePixel(context, x, y);
                        const uint8_t red = static_cast<uint8_t>(
                            (static_cast<uint16_t>(color.red) * _brightness) /
                            100U);
                        const uint8_t green = static_cast<uint8_t>(
                            (static_cast<uint16_t>(color.green) * _brightness) /
                            100U);
                        const uint8_t blue = static_cast<uint8_t>(
                            (static_cast<uint16_t>(color.blue) * _brightness) /
                            100U);
                        send.Pixel(
                            panelId, x, y, red, green, blue);
                    }
                }
                send.FrameReady(panelId);
            };

        renderPanel(
            PanelId::Strips5x72,
            STRIP_WIDTH,
            STRIP_HEIGHT,
            _stripHeat.data());
        renderPanel(
            PanelId::MatrixPlayer1,
            MATRIX_SIZE,
            MATRIX_SIZE,
            _matrixHeat.data());
        renderPanel(
            PanelId::MatrixPlayer2,
            MATRIX_SIZE,
            MATRIX_SIZE,
            _matrixHeat.data());
    }

    void ColorPatterns::AdvanceFrame()
    {
        _frame++;
        if ((_autoCycleSeconds > 0U) &&
            (_autoCycleTicks >=
                static_cast<uint32_t>(_autoCycleSeconds) *
                    AUTO_CYCLE_MS_PER_SECOND))
        {
            _autoCycleTicks = 0U;
            const uint8_t nextPattern = static_cast<uint8_t>(
                (_pattern + 1U) % static_cast<uint8_t>(EPattern::Count));
            _pattern = nextPattern;
            OnPatternChanged();
            return;
        }
        RenderFrame();
    }

    void ColorPatterns::SelectPattern(int8_t delta)
    {
        const int32_t count = static_cast<int32_t>(EPattern::Count);
        const int32_t next =
            ((static_cast<int32_t>(_pattern) + delta) % count + count) % count;
        if (next == static_cast<int32_t>(_pattern))
        {
            return;
        }
        _pattern = static_cast<uint8_t>(next);
        OnPatternChanged();
    }

    void ColorPatterns::SelectPalette(int8_t delta)
    {
        const int32_t count = static_cast<int32_t>(EPalette::Count);
        const int32_t next =
            ((static_cast<int32_t>(_palette) + delta) % count + count) % count;
        if (next == static_cast<int32_t>(_palette))
        {
            return;
        }
        _palette = static_cast<uint8_t>(next);
        _autoCycleTicks = 0U;
        UpdateStatusLcd();
        RenderFrame();
    }

    void ColorPatterns::SelectDensity(int8_t delta)
    {
        const int32_t count = static_cast<int32_t>(EDensity::Count);
        const int32_t next =
            ((static_cast<int32_t>(_density) + delta) % count + count) % count;
        if (next == static_cast<int32_t>(_density))
        {
            return;
        }
        _density = static_cast<uint8_t>(next);
        _autoCycleTicks = 0U;
        UpdateStatusLcd();
        RenderFrame();
    }

    void ColorPatterns::ChangeSpeed(int8_t delta)
    {
        const int32_t next = std::clamp<int32_t>(
            static_cast<int32_t>(_speedPercent) +
                (static_cast<int32_t>(delta) * SPEED_STEP),
            MIN_SPEED_PERCENT,
            MAX_SPEED_PERCENT);
        if (next == static_cast<int32_t>(_speedPercent))
        {
            return;
        }
        _speedPercent = static_cast<uint8_t>(next);
        _frameIntervalMs = static_cast<uint16_t>(
            BASE_FRAME_PERIOD_MS /
            static_cast<uint16_t>(_speedPercent));
        _autoCycleTicks = 0U;
        UpdateStatusLcd();
    }

    void ColorPatterns::OnPatternChanged()
    {
        ResetPatternState();
        _autoCycleTicks = 0U;
        UpdateStatusLcd();
        RenderFrame();
    }

    void ColorPatterns::RandomizeParameters()
    {
        const uint32_t patternValue = GetRandom().GetNext(
            static_cast<uint32_t>(EPattern::Count));
        _pattern = static_cast<uint8_t>(std::min<uint32_t>(
            patternValue, static_cast<uint32_t>(EPattern::Count) - 1U));

        const uint32_t paletteValue = GetRandom().GetNext(
            static_cast<uint32_t>(EPalette::Count));
        _palette = static_cast<uint8_t>(std::min<uint32_t>(
            paletteValue, static_cast<uint32_t>(EPalette::Count) - 1U));

        const uint32_t speedStep = GetRandom().GetNext(
            static_cast<uint32_t>(
                ((MAX_SPEED_PERCENT - MIN_SPEED_PERCENT) / SPEED_STEP) + 1U));
        _speedPercent = static_cast<uint8_t>(
            MIN_SPEED_PERCENT +
            (std::min<uint32_t>(
                speedStep,
                static_cast<uint32_t>(
                    ((MAX_SPEED_PERCENT - MIN_SPEED_PERCENT) / SPEED_STEP))) *
                SPEED_STEP));

        const uint32_t densityValue = GetRandom().GetNext(
            static_cast<uint32_t>(EDensity::Count));
        _density = static_cast<uint8_t>(std::min<uint32_t>(
            densityValue, static_cast<uint32_t>(EDensity::Count) - 1U));

        const uint32_t directionValue = GetRandom().GetNext(
            static_cast<uint32_t>(EDirection::Count));
        _direction = static_cast<uint8_t>(std::min<uint32_t>(
            directionValue, static_cast<uint32_t>(EDirection::Count) - 1U));

        _seed = GetRandom().GetNext();
        _frameIntervalMs = static_cast<uint16_t>(
            BASE_FRAME_PERIOD_MS /
            static_cast<uint16_t>(_speedPercent));
        OnPatternChanged();
    }

    void ColorPatterns::ResetParameters()
    {
        _pattern = static_cast<uint8_t>(EPattern::Rainbow);
        _palette = static_cast<uint8_t>(EPalette::Spectrum);
        _speedPercent = 100U;
        _density = static_cast<uint8_t>(EDensity::Medium);
        _direction = static_cast<uint8_t>(EDirection::Forward);
        _brightness = MAX_BRIGHTNESS;
        _autoCycleSeconds = 0U;
        _seed = 0U;
        _frameIntervalMs = static_cast<uint16_t>(
            BASE_FRAME_PERIOD_MS / 100U);
        ApplyBrightness();
        OnPatternChanged();
    }

    void ColorPatterns::TogglePaused()
    {
        _paused = !_paused;
        UpdateStatusLcd();
        if (!_paused)
        {
            RenderFrame();
        }
    }

    void ColorPatterns::Start()
    {
        Application::Start();
        ApplySettings();
        _paused = false;
        _j2ButtonDown = false;
        _j2LongFired = false;
        _hasJ2Release = false;
        _frame = 0U;
        _tickCount = 0U;
        _frameAccumulator = 0U;
        _autoCycleTicks = 0U;
        _j2HoldTicks = 0U;
        ResetPatternState();
        ApplyBrightness();
        UpdateStatusLcd();
        RenderFrame();
    }

    void ColorPatterns::Resume()
    {
        Application::Resume();
        ApplySettings();
        _paused = false;
        _j2ButtonDown = false;
        _j2LongFired = false;
        _hasJ2Release = false;
        _frameAccumulator = 0U;
        _autoCycleTicks = 0U;
        ResetPatternState();
        ApplyBrightness();
        UpdateStatusLcd();
        RenderFrame();
    }

    void ColorPatterns::Tick()
    {
        if (GetState() != IApplication::EState::Running)
        {
            return;
        }

        _tickCount++;
        if (_j2ButtonDown)
        {
            if (_j2HoldTicks < J2_RESET_HOLD_TICKS)
            {
                _j2HoldTicks++;
            }
            if ((_j2HoldTicks >= J2_RESET_HOLD_TICKS) && !_j2LongFired)
            {
                _j2LongFired = true;
                ResetParameters();
            }
        }

        if (_paused)
        {
            return;
        }

        if (_autoCycleSeconds > 0U)
        {
            _autoCycleTicks++;
        }
        _frameAccumulator++;
        if (_frameAccumulator >= _frameIntervalMs)
        {
            _frameAccumulator = 0U;
            AdvanceFrame();
        }
    }

    void ColorPatterns::OnJoystickDirectionChanged(
        EJoystickId id,
        EJoystickDirection direction)
    {
        if (GetState() != IApplication::EState::Running)
        {
            return;
        }

        if (id == EJoystickId::Player1)
        {
            switch (direction)
            {
            case EJoystickDirection::Up:
                SelectPattern(-1);
                break;

            case EJoystickDirection::Down:
                SelectPattern(1);
                break;

            case EJoystickDirection::Left:
                SelectPalette(-1);
                break;

            case EJoystickDirection::Right:
                SelectPalette(1);
                break;

            default:
                break;
            }
        }
        else
        {
            switch (direction)
            {
            case EJoystickDirection::Up:
                ChangeSpeed(1);
                break;

            case EJoystickDirection::Down:
                ChangeSpeed(-1);
                break;

            case EJoystickDirection::Left:
                SelectDensity(-1);
                break;

            case EJoystickDirection::Right:
                SelectDensity(1);
                break;

            default:
                break;
            }
        }
    }

    void ColorPatterns::OnJoystickButtonChanged(
        EJoystickId id,
        bool state)
    {
        if (GetState() != IApplication::EState::Running)
        {
            return;
        }

        if (id == EJoystickId::Player1)
        {
            if (state)
            {
                TogglePaused();
            }
            return;
        }

        if (state)
        {
            if (!_j2ButtonDown)
            {
                _j2ButtonDown = true;
                _j2HoldTicks = 0U;
                _j2LongFired = false;
                if (_hasJ2Release &&
                    ((_tickCount - _lastJ2ReleaseTick) <=
                        J2_DOUBLE_PRESS_TICKS))
                {
                    ResetParameters();
                }
                else
                {
                    RandomizeParameters();
                }
            }
        }
        else if (_j2ButtonDown)
        {
            _j2ButtonDown = false;
            _hasJ2Release = true;
            _lastJ2ReleaseTick = _tickCount;
        }
    }

    void ColorPatterns::OnSystemButtonChanged(bool /*state*/)
    {
        // No actions required.
    }
}
