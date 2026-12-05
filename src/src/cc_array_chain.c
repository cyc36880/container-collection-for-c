#include "../inc/cc_array_chain.h"
#include "../inc/cc_array.h"
#include "../inc/cc_list.h"
#include <stdint.h>
#include <string.h>

int cc_array_chain_node_new(cc_array_chain_t *self);

int cc_array_chain_add_elem(cc_array_chain_t *self, void *elem)
{
	if (!self || !elem || self->total_nums == SIZE_MAX)
		return 1;
	if (!self->cursor || self->cursor_index == self->node_elem_nums) {
		if (cc_array_chain_node_new(self))
			return 2;
	}
	cc_array_set_unsafe(self->cursor, self->cursor_index, elem);
	++self->cursor_index;
	++self->total_nums;
	return 0;
}

int cc_array_chain_append(cc_array_chain_t *self, void *data, size_t nums)
{
	if (!self || (nums && !data) || nums > SIZE_MAX / self->node_elem_size ||
			nums > SIZE_MAX - self->total_nums)
		return 1;
	size_t i;
	for (i = 0; i < nums; i++) {
		if (cc_array_chain_add_elem(self,
				(char *)data + i * self->node_elem_size))
			return 1;
	}
	return 0;
}

/* Return the byte size of the chain node. */
static size_t cc_array_chain_node_size(cc_array_chain_t *self, size_t index)
{
	size_t n;
	n = self->total_nums - self->node_elem_nums * index;
	if (n > self->node_elem_nums)
		return self->node_elem_nums * self->node_elem_size;
	else
		return n * self->node_elem_size;
}

int cc_array_chain_to_array(cc_array_chain_t *self,
		cc_array_t **result, int nums_to_reserve)
{
	cc_list_iter_t iter;
	cc_array_t *r, **tmp;
	size_t i;

	if (!result)
		return 1;
	*result = NULL;
	if (!self || nums_to_reserve < 0 || (size_t)nums_to_reserve > SIZE_MAX - self->total_nums)
		return 1;
	if (cc_array_new(&r, self->total_nums + (size_t)nums_to_reserve,
				self->node_elem_size))
		goto fail1;

	if (cc_list_iter_init(&iter, self->node_chain, 0))
		goto fail2;

	while (!cc_iter_next(&iter, &tmp, &i))
		memcpy(r->data + self->node_elem_nums * i * self->node_elem_size, (*tmp)->data,
				cc_array_chain_node_size(self, i));

	*result = r;
	return 0;

fail2:
	cc_array_delete(r);
fail1:
	return 1;
}

int cc_array_chain_new(cc_array_chain_t **self, int node_elem_nums,
		int node_elem_size)
{
	cc_array_chain_t *tmp;

	if (!self)
		return 1;
	*self = NULL;
	if (node_elem_nums <= 0 || node_elem_size <= 0 ||
			(size_t)node_elem_nums > SIZE_MAX / (size_t)node_elem_size)
		return 1;
	tmp = cc_alloc(sizeof(*tmp));
	if (tmp == NULL)
		goto fail1;
	if (cc_list_new(&tmp->node_chain))
		goto fail2;

	tmp->node_elem_nums = node_elem_nums;
	tmp->node_elem_size = node_elem_size;
	tmp->cursor = NULL;
	tmp->cursor_index = 0;
	tmp->total_nums = 0;

	*self = tmp;
	return 0;

//fail3:
//	cc_list_delete(tmp->node_chain);
fail2:
	cc_free(tmp);
fail1:
	return 1;
}

int cc_array_chain_delete(cc_array_chain_t *self)
{
	cc_list_iter_t iter;
	cc_array_t **tmp;

	if (cc_list_iter_init(&iter, self->node_chain, 0))
		return 1;

	while (!cc_iter_next(&iter, &tmp, NULL)) {
		if (cc_array_delete(*tmp))
			return 2;
	}

	if (cc_list_delete(self->node_chain))
		return 3;

	cc_free(self);
	return 0;
}

int cc_array_chain_node_new(cc_array_chain_t *self)
{
	cc_array_t *arr;

	if (cc_array_new(&arr, self->node_elem_nums, self->node_elem_size))
		goto fail1;
	if (cc_list_insert_tail(self->node_chain, arr))
		goto fail2;

	self->cursor = arr;
	self->cursor_index = 0;
	return 0;

fail2:
	cc_array_delete(arr);
fail1:
	return 1;
}
