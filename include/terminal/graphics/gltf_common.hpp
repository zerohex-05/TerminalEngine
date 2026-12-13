// Define once
#pragma once

// Libraries
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <syoyo/tiny_gltf_v3.h>
#include <ozz/base/maths/simd_math.h>
#include <ozz/base/maths/soa_transform.h>
#include <ozz/base/maths/transform.h>

// Namespace
namespace Terminal::Graphics::gltf {
  // Structures
  struct AttrView { const uint8_t* base; uint32_t stride; };
  struct AccView {
    const uint8_t* base;
    uint32_t stride;
    uint64_t count;
    int32_t  component_type;
    int32_t  normalized;
    uint32_t components;
  };

  // Functions
  inline uint32_t comp_size(uint32_t ct) {
    switch (ct) {
      case TG3_COMPONENT_TYPE_BYTE:
      case TG3_COMPONENT_TYPE_UNSIGNED_BYTE: return 1;
      case TG3_COMPONENT_TYPE_SHORT:
      case TG3_COMPONENT_TYPE_UNSIGNED_SHORT: return 2;
      default: return 4;
    }
  }
  inline uint32_t components_of(int32_t type) {
    switch (type) {
      case TG3_TYPE_SCALAR: return 1;
      case TG3_TYPE_VEC2:   return 2;
      case TG3_TYPE_VEC3:   return 3;
      case TG3_TYPE_VEC4:   return 4;
      case TG3_TYPE_MAT4:   return 16;
      default:              return 1;
    }
  }
  inline const tg3_accessor* find_accessor(const tg3_model& model,
    const tg3_primitive& prim,
    const char* semantic) {
    for (uint32_t i = 0; i < prim.attributes_count; i++) {
      const tg3_str_int_pair& p = prim.attributes[i];
      if (p.key.len == (uint32_t)strlen(semantic)
        && memcmp(p.key.data, semantic, p.key.len) == 0) {
        return &model.accessors[p.value];
      }
    }
    return nullptr;
  }
  inline AttrView attr_view(const tg3_model& m, const tg3_accessor& a) {
    const tg3_buffer_view& bv = m.buffer_views[a.buffer_view];
    uint32_t n = (a.type == TG3_TYPE_VEC3 ? 3 : a.type == TG3_TYPE_VEC2 ? 2 : 4);
    return { m.buffers[bv.buffer].data.data + bv.byte_offset + a.byte_offset,
      bv.byte_stride ? bv.byte_stride : comp_size(a.component_type) * n
    };
  }
  inline AccView acc_view(const tg3_model& m, const tg3_accessor& a) {
    const tg3_buffer_view& bv = m.buffer_views[a.buffer_view];
    uint32_t comps = components_of(a.type);
    return { m.buffers[bv.buffer].data.data + bv.byte_offset + a.byte_offset,
      bv.byte_stride ? bv.byte_stride : comp_size(a.component_type) * comps,
      a.count, a.component_type, a.normalized, comps };
  }
  inline float read_component(const uint8_t* p, int32_t ct, int32_t norm) {
    switch (ct) {
      case TG3_COMPONENT_TYPE_FLOAT:          { float    v; memcpy(&v, p, 4); return v; }
      case TG3_COMPONENT_TYPE_UNSIGNED_BYTE:  { uint8_t  v; memcpy(&v, p, 1); return norm ? v / 255.0f   : (float)v; }
      case TG3_COMPONENT_TYPE_BYTE:           { int8_t   v; memcpy(&v, p, 1); return norm ? std::max(v / 127.0f,   -1.0f) : (float)v; }
      case TG3_COMPONENT_TYPE_UNSIGNED_SHORT: { uint16_t v; memcpy(&v, p, 2); return norm ? v / 65535.0f : (float)v; }
      case TG3_COMPONENT_TYPE_SHORT:          { int16_t  v; memcpy(&v, p, 2); return norm ? std::max(v / 32767.0f, -1.0f) : (float)v; }
      default: return 0.0f;
    }
  }
  inline ozz::math::Float3 read_vec3(const uint8_t* p, uint32_t stride,
    int32_t ct, int32_t norm) {
    if (!stride) stride = comp_size(ct) * 3;
    return ozz::math::Float3(read_component(p, ct, norm),
      read_component(p + stride, ct, norm),
      read_component(p + stride * 2, ct, norm));
  }
  inline ozz::math::Quaternion read_quat(const uint8_t* p, uint32_t stride,
    int32_t ct, int32_t norm) {
    if (!stride) stride = comp_size(ct) * 4;
    return ozz::math::Quaternion(read_component(p, ct, norm),
      read_component(p + stride, ct, norm),
      read_component(p + stride * 2, ct, norm),
      read_component(p + stride * 3, ct, norm));
  }
}
