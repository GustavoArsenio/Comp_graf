#include "../projects/teste/bmp24.hpp"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using std::int32_t;
using std::uint8_t;
using std::uint16_t;
using std::uint32_t;

#define ASSERT_EQ(a, b) do { if ((a) != (b)) { fprintf(stderr, "FAIL: %s == %s at line %d\n", #a, #b, __LINE__); exit(1); } } while(0)
#define ASSERT_TRUE(x) do { if (!(x)) { fprintf(stderr, "FAIL: %s at line %d\n", #x, __LINE__); exit(1); } } while(0)

void test_basic_bgr_to_rgb() {
    printf("Test: BGR -> RGB conversion\n");

    // Create minimal 2x2 BMP (bottom-up)
    std::vector<uint8_t> bmp(54 + 2*4*2);  // header + 2 rows of stride 4

    // Signature
    bmp[0] = 'B'; bmp[1] = 'M';

    // File size (not checked in decoder, but set it)
    uint32_t fileSize = bmp.size();
    memcpy(&bmp[2], &fileSize, 4);

    // Pixel offset
    uint32_t offset = 54;
    memcpy(&bmp[10], &offset, 4);

    // DIB header size
    uint32_t dibSize = 40;
    memcpy(&bmp[14], &dibSize, 4);

    // Width, Height (bottom-up)
    int32_t width = 2, height = 2;
    memcpy(&bmp[18], &width, 4);
    memcpy(&bmp[22], &height, 4);

    // Planes
    uint16_t planes = 1;
    memcpy(&bmp[26], &planes, 2);

    // Bits per pixel
    uint16_t bpp = 24;
    memcpy(&bmp[28], &bpp, 2);

    // Compression (BI_RGB = 0)
    uint32_t compression = 0;
    memcpy(&bmp[30], &compression, 4);

    // Fill pixel data: bottom row first (y=1 in BMP), then top row (y=0)
    // Row at offset 54: bottom row of image (BMP y=1)
    // Pixel (0,1): BGR = [0x11, 0x22, 0x33] -> RGB = [0x33, 0x22, 0x11]
    bmp[54+0] = 0x11; bmp[54+1] = 0x22; bmp[54+2] = 0x33;
    // Pixel (1,1): BGR = [0x44, 0x55, 0x66] -> RGB = [0x66, 0x55, 0x44]
    bmp[54+3] = 0x44; bmp[54+4] = 0x55; bmp[54+5] = 0x66;
    // Padding (stride=8 for width=2)
    bmp[54+6] = 0; bmp[54+7] = 0;

    // Row at offset 62: top row of image (BMP y=0)
    // Pixel (0,0): BGR = [0xAA, 0xBB, 0xCC] -> RGB = [0xCC, 0xBB, 0xAA]
    bmp[54+8] = 0xAA; bmp[54+9] = 0xBB; bmp[54+10] = 0xCC;
    // Pixel (1,0): BGR = [0xDD, 0xEE, 0xFF] -> RGB = [0xFF, 0xEE, 0xDD]
    bmp[54+11] = 0xDD; bmp[54+12] = 0xEE; bmp[54+13] = 0xFF;
    // Padding
    bmp[54+14] = 0; bmp[54+15] = 0;

    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(result.ok);
    ASSERT_EQ(result.width, 2);
    ASSERT_EQ(result.height, 2);
    ASSERT_EQ(result.rgb.size(), 2*2*3);

    // Check top-left pixel (0,0) -> RGB = [0xCC, 0xBB, 0xAA]
    ASSERT_EQ(result.rgb[0], 0xCC);
    ASSERT_EQ(result.rgb[1], 0xBB);
    ASSERT_EQ(result.rgb[2], 0xAA);

    // Check top-right pixel (1,0) -> RGB = [0xFF, 0xEE, 0xDD]
    ASSERT_EQ(result.rgb[3], 0xFF);
    ASSERT_EQ(result.rgb[4], 0xEE);
    ASSERT_EQ(result.rgb[5], 0xDD);

    // Check bottom-left pixel (0,1) -> RGB = [0x33, 0x22, 0x11]
    ASSERT_EQ(result.rgb[6], 0x33);
    ASSERT_EQ(result.rgb[7], 0x22);
    ASSERT_EQ(result.rgb[8], 0x11);

    // Check bottom-right pixel (1,1) -> RGB = [0x66, 0x55, 0x44]
    ASSERT_EQ(result.rgb[9], 0x66);
    ASSERT_EQ(result.rgb[10], 0x55);
    ASSERT_EQ(result.rgb[11], 0x44);

    printf("PASS\n");
}

void test_top_down() {
    printf("Test: Top-down BMP (negative height)\n");

    std::vector<uint8_t> bmp(54 + 2*4*2);

    bmp[0] = 'B'; bmp[1] = 'M';
    uint32_t fileSize = bmp.size();
    memcpy(&bmp[2], &fileSize, 4);
    uint32_t offset = 54;
    memcpy(&bmp[10], &offset, 4);
    uint32_t dibSize = 40;
    memcpy(&bmp[14], &dibSize, 4);

    int32_t width = 2;
    int32_t height = -2;  // Top-down
    memcpy(&bmp[18], &width, 4);
    memcpy(&bmp[22], &height, 4);

    uint16_t planes = 1;
    memcpy(&bmp[26], &planes, 2);
    uint16_t bpp = 24;
    memcpy(&bmp[28], &bpp, 2);
    uint32_t compression = 0;
    memcpy(&bmp[30], &compression, 4);

    // Top-down: first row in file is top of image (y=0)
    // Row at offset 54: y=0
    bmp[54+0] = 0x11; bmp[54+1] = 0x22; bmp[54+2] = 0x33;
    bmp[54+3] = 0x44; bmp[54+4] = 0x55; bmp[54+5] = 0x66;
    bmp[54+6] = 0; bmp[54+7] = 0;

    // Row at offset 62: y=1
    bmp[54+8] = 0xAA; bmp[54+9] = 0xBB; bmp[54+10] = 0xCC;
    bmp[54+11] = 0xDD; bmp[54+12] = 0xEE; bmp[54+13] = 0xFF;
    bmp[54+14] = 0; bmp[54+15] = 0;

    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(result.ok);
    ASSERT_EQ(result.width, 2);
    ASSERT_EQ(result.height, 2);

    // Top-left (0,0) should be from first row: RGB = [0x33, 0x22, 0x11]
    ASSERT_EQ(result.rgb[0], 0x33);
    ASSERT_EQ(result.rgb[1], 0x22);
    ASSERT_EQ(result.rgb[2], 0x11);

    // Bottom-left (0,1) should be from second row: RGB = [0xCC, 0xBB, 0xAA]
    ASSERT_EQ(result.rgb[6], 0xCC);
    ASSERT_EQ(result.rgb[7], 0xBB);
    ASSERT_EQ(result.rgb[8], 0xAA);

    printf("PASS\n");
}

void test_padding() {
    printf("Test: Stride padding (width=1, stride=4)\n");

    std::vector<uint8_t> bmp(54 + 4*2);  // 2 rows, each padded to 4 bytes

    bmp[0] = 'B'; bmp[1] = 'M';
    uint32_t fileSize = bmp.size();
    memcpy(&bmp[2], &fileSize, 4);
    uint32_t offset = 54;
    memcpy(&bmp[10], &offset, 4);
    uint32_t dibSize = 40;
    memcpy(&bmp[14], &dibSize, 4);

    int32_t width = 1, height = 2;
    memcpy(&bmp[18], &width, 4);
    memcpy(&bmp[22], &height, 4);

    uint16_t planes = 1;
    memcpy(&bmp[26], &planes, 2);
    uint16_t bpp = 24;
    memcpy(&bmp[28], &bpp, 2);
    uint32_t compression = 0;
    memcpy(&bmp[30], &compression, 4);

    // Bottom row (y=1) at offset 54
    bmp[54+0] = 0x11; bmp[54+1] = 0x22; bmp[54+2] = 0x33;
    bmp[54+3] = 0xFF;  // Padding

    // Top row (y=0) at offset 58
    bmp[58+0] = 0xAA; bmp[58+1] = 0xBB; bmp[58+2] = 0xCC;
    bmp[58+3] = 0xFF;  // Padding

    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(result.ok);
    ASSERT_EQ(result.width, 1);
    ASSERT_EQ(result.height, 2);

    // Top pixel (0,0) from second row: RGB = [0xCC, 0xBB, 0xAA]
    ASSERT_EQ(result.rgb[0], 0xCC);
    ASSERT_EQ(result.rgb[1], 0xBB);
    ASSERT_EQ(result.rgb[2], 0xAA);

    // Bottom pixel (0,1) from first row: RGB = [0x33, 0x22, 0x11]
    ASSERT_EQ(result.rgb[3], 0x33);
    ASSERT_EQ(result.rgb[4], 0x22);
    ASSERT_EQ(result.rgb[5], 0x11);

    printf("PASS\n");
}

void test_invalid_signature() {
    printf("Test: Invalid signature\n");
    std::vector<uint8_t> bmp(54, 0);
    bmp[0] = 'X'; bmp[1] = 'M';
    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(!result.ok);
    printf("PASS\n");
}

void test_truncated() {
    printf("Test: Truncated file\n");
    std::vector<uint8_t> bmp(10, 0);
    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(!result.ok);
    printf("PASS\n");
}

void test_invalid_dib() {
    printf("Test: Invalid DIB size\n");
    std::vector<uint8_t> bmp(54, 0);
    bmp[0] = 'B'; bmp[1] = 'M';
    uint32_t dibSize = 20;  // Too small
    memcpy(&bmp[14], &dibSize, 4);
    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(!result.ok);
    printf("PASS\n");
}

void test_invalid_offset() {
    printf("Test: Invalid pixel offset (invades header)\n");
    std::vector<uint8_t> bmp(100, 0);
    bmp[0] = 'B'; bmp[1] = 'M';
    uint32_t dibSize = 40;
    memcpy(&bmp[14], &dibSize, 4);
    int32_t width = 2, height = 2;
    memcpy(&bmp[18], &width, 4);
    memcpy(&bmp[22], &height, 4);
    uint16_t planes = 1;
    memcpy(&bmp[26], &planes, 2);
    uint16_t bpp = 24;
    memcpy(&bmp[28], &bpp, 2);
    uint32_t offset = 30;  // Invalid: < 54
    memcpy(&bmp[10], &offset, 4);
    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(!result.ok);
    printf("PASS\n");
}

void test_invalid_dimensions() {
    printf("Test: Invalid dimensions (zero width)\n");
    std::vector<uint8_t> bmp(100, 0);
    bmp[0] = 'B'; bmp[1] = 'M';
    uint32_t dibSize = 40;
    memcpy(&bmp[14], &dibSize, 4);
    int32_t width = 0, height = 2;
    memcpy(&bmp[18], &width, 4);
    memcpy(&bmp[22], &height, 4);
    uint16_t planes = 1;
    memcpy(&bmp[26], &planes, 2);
    uint16_t bpp = 24;
    memcpy(&bmp[28], &bpp, 2);
    uint32_t offset = 54;
    memcpy(&bmp[10], &offset, 4);
    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(!result.ok);
    printf("PASS\n");
}

void test_invalid_compression() {
    printf("Test: Unsupported compression\n");
    std::vector<uint8_t> bmp(100, 0);
    bmp[0] = 'B'; bmp[1] = 'M';
    uint32_t dibSize = 40;
    memcpy(&bmp[14], &dibSize, 4);
    int32_t width = 2, height = 2;
    memcpy(&bmp[18], &width, 4);
    memcpy(&bmp[22], &height, 4);
    uint16_t planes = 1;
    memcpy(&bmp[26], &planes, 2);
    uint16_t bpp = 24;
    memcpy(&bmp[28], &bpp, 2);
    uint32_t compression = 1;  // BI_RLE8, not supported
    memcpy(&bmp[30], &compression, 4);
    uint32_t offset = 54;
    memcpy(&bmp[10], &offset, 4);
    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(!result.ok);
    printf("PASS\n");
}

void test_invalid_bitdepth() {
    printf("Test: Unsupported bit depth (8 bits)\n");
    std::vector<uint8_t> bmp(100, 0);
    bmp[0] = 'B'; bmp[1] = 'M';
    uint32_t dibSize = 40;
    memcpy(&bmp[14], &dibSize, 4);
    int32_t width = 2, height = 2;
    memcpy(&bmp[18], &width, 4);
    memcpy(&bmp[22], &height, 4);
    uint16_t planes = 1;
    memcpy(&bmp[26], &planes, 2);
    uint16_t bpp = 8;  // Not 24
    memcpy(&bmp[28], &bpp, 2);
    uint32_t compression = 0;
    memcpy(&bmp[30], &compression, 4);
    uint32_t offset = 54;
    memcpy(&bmp[10], &offset, 4);
    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(!result.ok);
    printf("PASS\n");
}

void test_invalid_planes() {
    printf("Test: Invalid planes (not 1)\n");
    std::vector<uint8_t> bmp(100, 0);
    bmp[0] = 'B'; bmp[1] = 'M';
    uint32_t dibSize = 40;
    memcpy(&bmp[14], &dibSize, 4);
    int32_t width = 2, height = 2;
    memcpy(&bmp[18], &width, 4);
    memcpy(&bmp[22], &height, 4);
    uint16_t planes = 2;  // Not 1
    memcpy(&bmp[26], &planes, 2);
    uint16_t bpp = 24;
    memcpy(&bmp[28], &bpp, 2);
    uint32_t compression = 0;
    memcpy(&bmp[30], &compression, 4);
    uint32_t offset = 54;
    memcpy(&bmp[10], &offset, 4);
    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(!result.ok);
    printf("PASS\n");
}

void test_null_input() {
    printf("Test: Null input\n");
    auto result = bmp24::decode(NULL, 54);
    ASSERT_TRUE(!result.ok);
    printf("PASS\n");
}

void test_truncated_extended_header() {
    printf("Test: Truncated extended DIB header\n");
    std::vector<uint8_t> bmp(54, 0);
    bmp[0] = 'B'; bmp[1] = 'M';
    uint32_t dibSize = 124;
    memcpy(&bmp[14], &dibSize, 4);
    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(!result.ok);
    printf("PASS\n");
}

void test_excessive_dimensions() {
    printf("Test: Excessive dimensions\n");
    std::vector<uint8_t> bmp(54, 0);
    bmp[0] = 'B'; bmp[1] = 'M';
    uint32_t dibSize = 40;
    uint32_t offset = 54;
    int32_t width = 0x7fffffff, height = 0x7fffffff;
    memcpy(&bmp[10], &offset, 4);
    memcpy(&bmp[14], &dibSize, 4);
    memcpy(&bmp[18], &width, 4);
    memcpy(&bmp[22], &height, 4);
    uint16_t planes = 1, bpp = 24;
    memcpy(&bmp[26], &planes, 2);
    memcpy(&bmp[28], &bpp, 2);
    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(!result.ok);
    printf("PASS\n");
}

void test_inconsistent_declared_size() {
    printf("Test: Inconsistent declared BMP size\n");
    std::vector<uint8_t> bmp(58, 0);
    bmp[0] = 'B'; bmp[1] = 'M';
    uint32_t fileSize = 54, offset = 54, dibSize = 40;
    int32_t width = 1, height = 1;
    uint16_t planes = 1, bpp = 24;
    memcpy(&bmp[2], &fileSize, 4);
    memcpy(&bmp[10], &offset, 4);
    memcpy(&bmp[14], &dibSize, 4);
    memcpy(&bmp[18], &width, 4);
    memcpy(&bmp[22], &height, 4);
    memcpy(&bmp[26], &planes, 2);
    memcpy(&bmp[28], &bpp, 2);
    auto result = bmp24::decode(bmp.data(), bmp.size());
    ASSERT_TRUE(!result.ok);
    printf("PASS\n");
}

void test_real_fixture() {
    printf("Test: Real fixture tijolos.bmp\n");

    FILE* f = fopen("projects/teste/tijolos.bmp", "rb");
    if (!f) {
        fprintf(stderr, "Cannot open tijolos.bmp\n");
        exit(1);
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    std::vector<uint8_t> data(size);
    size_t read = fread(data.data(), 1, size, f);
    fclose(f);

    ASSERT_EQ(read, (size_t)size);

    auto result = bmp24::decode(data.data(), data.size());
    ASSERT_TRUE(result.ok);
    ASSERT_EQ(result.width, 128);
    ASSERT_EQ(result.height, 128);
    ASSERT_EQ(result.rgb.size(), 128*128*3);

    printf("PASS\n");
}

int main() {
    test_basic_bgr_to_rgb();
    test_top_down();
    test_padding();
    test_invalid_signature();
    test_truncated();
    test_invalid_dib();
    test_invalid_offset();
    test_invalid_dimensions();
    test_invalid_compression();
    test_invalid_bitdepth();
    test_invalid_planes();
    test_null_input();
    test_truncated_extended_header();
    test_excessive_dimensions();
    test_inconsistent_declared_size();
    test_real_fixture();

    printf("\nAll tests passed!\n");
    return 0;
}
