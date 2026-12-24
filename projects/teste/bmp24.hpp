#ifndef BMP24_HPP
#define BMP24_HPP

#include <cstddef>
#include <cstdint>
#include <limits>
#include <new>
#include <string>
#include <vector>

namespace bmp24 {

struct DecodeResult {
	std::vector<std::uint8_t> rgb; // RGB pixels, first row is the image's top row.
	int width = 0;
	int height = 0;
	bool ok = false;
	std::string error;
};

inline std::uint16_t read_u16(const std::uint8_t* data, std::size_t offset) {
	return static_cast<std::uint16_t>(data[offset]) |
		(static_cast<std::uint16_t>(data[offset + 1]) << 8);
}

inline std::uint32_t read_u32(const std::uint8_t* data, std::size_t offset) {
	return static_cast<std::uint32_t>(data[offset]) |
		(static_cast<std::uint32_t>(data[offset + 1]) << 8) |
		(static_cast<std::uint32_t>(data[offset + 2]) << 16) |
		(static_cast<std::uint32_t>(data[offset + 3]) << 24);
}

inline DecodeResult decode(const std::uint8_t* data, std::size_t len) {
	DecodeResult result;
	if (data == NULL || len < 54) {
		result.error = "Arquivo BMP ausente ou truncado";
		return result;
	}
	if (data[0] != 'B' || data[1] != 'M') {
		result.error = "Assinatura BMP inválida";
		return result;
	}

	const std::uint32_t dib_size = read_u32(data, 14);
	if (dib_size < 40 || static_cast<std::size_t>(dib_size) > len - 14) {
		result.error = "Cabeçalho DIB inválido ou truncado";
		return result;
	}
	const std::uint64_t header_end = static_cast<std::uint64_t>(14) + dib_size;
	const std::uint32_t pixel_offset = read_u32(data, 10);
	if (pixel_offset < header_end || pixel_offset > len) {
		result.error = "Offset dos pixels inválido";
		return result;
	}

	const std::uint32_t raw_width = read_u32(data, 18);
	const std::uint32_t raw_height = read_u32(data, 22);
	const std::int64_t signed_width = raw_width <= 0x7fffffffU
		? static_cast<std::int64_t>(raw_width)
		: static_cast<std::int64_t>(raw_width) - 0x100000000LL;
	const std::int64_t signed_height = raw_height <= 0x7fffffffU
		? static_cast<std::int64_t>(raw_height)
		: static_cast<std::int64_t>(raw_height) - 0x100000000LL;
	if (signed_width <= 0 || signed_height == 0 || signed_height == (-2147483647LL - 1)) {
		result.error = "Dimensões BMP inválidas";
		return result;
	}
	const std::uint64_t width = static_cast<std::uint64_t>(signed_width);
	const std::uint64_t height = static_cast<std::uint64_t>(signed_height < 0 ? -signed_height : signed_height);
	const std::uint64_t max_output = 64ULL * 1024ULL * 1024ULL;
	if (width > static_cast<std::uint64_t>(std::numeric_limits<int>::max()) ||
		height > static_cast<std::uint64_t>(std::numeric_limits<int>::max()) ||
		width > max_output / 3ULL || height > max_output / (width * 3ULL)) {
		result.error = "Imagem excede limites de dimensão ou 64 MiB";
		return result;
	}

	if (read_u16(data, 26) != 1 || read_u16(data, 28) != 24 || read_u32(data, 30) != 0) {
		result.error = "BMP deve ser 24-bit, BI_RGB e conter um plano";
		return result;
	}

	const std::uint64_t row_bytes = width * 3ULL;
	const std::uint64_t stride = (row_bytes + 3ULL) & ~3ULL;
	const std::uint64_t pixel_bytes = stride * height;
	if (pixel_bytes > static_cast<std::uint64_t>(len - pixel_offset)) {
		result.error = "Dados de pixels truncados";
		return result;
	}
	const std::uint32_t declared_size = read_u32(data, 2);
	const std::uint32_t declared_pixels = read_u32(data, 34);
	if ((declared_size != 0 &&
		(static_cast<std::uint64_t>(declared_size) < pixel_offset + pixel_bytes || declared_size > len)) ||
		(declared_pixels != 0 && declared_pixels < pixel_bytes)) {
		result.error = "Tamanho BMP declarado inconsistente";
		return result;
	}

	const std::size_t out_width = static_cast<std::size_t>(width);
	const std::size_t out_height = static_cast<std::size_t>(height);
	try {
		result.rgb.resize(out_width * out_height * 3U);
	} catch (const std::bad_alloc &) {
		result.error = "Falha ao alocar pixels decodificados";
		return result;
	}
	const bool top_down = signed_height < 0;
	for (std::size_t y = 0; y < out_height; ++y) {
		const std::size_t source_y = top_down ? y : out_height - 1U - y;
		const std::size_t source_offset = static_cast<std::size_t>(pixel_offset) +
			static_cast<std::size_t>(source_y * stride);
		const std::size_t target_offset = y * out_width * 3U;
		for (std::size_t x = 0; x < out_width; ++x) {
			const std::size_t src = source_offset + x * 3U;
			const std::size_t dst = target_offset + x * 3U;
			result.rgb[dst] = data[src + 2U];
			result.rgb[dst + 1U] = data[src + 1U];
			result.rgb[dst + 2U] = data[src];
		}
	}
	result.width = static_cast<int>(width);
	result.height = static_cast<int>(height);
	result.ok = true;
	return result;
}

} // namespace bmp24

#endif // BMP24_HPP
