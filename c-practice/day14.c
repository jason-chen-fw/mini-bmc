#include <stdio.h>
#include <stdint.h>

float mcp9808_to_celsius(uint16_t v)
{
    uint16_t swapped = (v<<8 | v>>8);    // 1. 對調
    uint16_t raw = swapped & 0x0fff;        // 2. 遮罩
    return raw/16.0;                // 3. 除以 16
}

int main(void)
{
    printf("%.4f\n", mcp9808_to_celsius(0x75c1));
    printf("%.4f\n", mcp9808_to_celsius(0x9fc1));
    return 0;
}