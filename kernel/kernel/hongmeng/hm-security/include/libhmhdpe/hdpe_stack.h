/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE sanity check stack helper functions and constants
* Author: Waterloo Data and Privacy Protection Technology Lab
* Create: Mon Mar 31 11:01:33 2025
*/
#ifndef HDPE_STACK_H
#define HDPE_STACK_H

#include <stdlib.h>

#define HDPE_BITS_PER_BYTE 8U

typedef enum {
	STATE_UNVISITED = 0,
	STATE_VISITED   = 1,
	STATE_VISITING  = 2,
} state_t;

typedef struct hdpe_state_data_t {
	uint8_t bits_per_node;
	uint8_t nodes_per_byte;
	uint8_t state_mask;
} hdpe_state_data_t;

static inline void stack_push(uint16_t *stack_buf, uint16_t *stack_top,
							  const uint16_t index)
{
	stack_buf[(*stack_top)++] = index;
}

static inline uint16_t get_stack_top(const uint16_t *stack_buf, uint16_t *stack_top)
{
	return stack_buf[(*stack_top) - 1];
}

static inline void stack_pop(uint16_t *stack_top)
{
	(*stack_top)--;
}

static inline state_t get_state(const hdpe_state_data_t *hdpe_state_data,
								const uint8_t *state_buf, const uint16_t idx)
{
	uint8_t byte = state_buf[idx / hdpe_state_data->nodes_per_byte];
	uint16_t shift = (idx % hdpe_state_data->nodes_per_byte) * hdpe_state_data->bits_per_node;
	return (state_t)((byte >> shift) & hdpe_state_data->state_mask);
}

static inline void set_state(const hdpe_state_data_t *hdpe_state_data,
							 uint8_t *state_buf, const uint16_t idx,
							 const state_t state)
{
	uint8_t byte = state_buf[idx / hdpe_state_data->nodes_per_byte];
	uint16_t shift = (idx % hdpe_state_data->nodes_per_byte) * hdpe_state_data->bits_per_node;
	uint8_t mask = hdpe_state_data->state_mask << shift;
	/* byte & mask handles the irrelevant data stored in the same byte. */
	/* s & mask handles the data being set. */
	byte = (byte & ~mask) | ((state & hdpe_state_data->state_mask) << shift);
	state_buf[idx / hdpe_state_data->nodes_per_byte] = byte;
}

#endif
