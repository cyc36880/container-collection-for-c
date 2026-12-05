#include "../inc/cc_list_stack.h"
#include <stdint.h>
#include <stdlib.h>

static int push_entry(void *self, void *data)
{
	return cc_list_stack_push(self, data);
}

static int pop_entry(void *self, void **result)
{
	return cc_list_stack_pop(self, result);
}

static int peek_entry(void *self, void **result)
{
	return cc_list_stack_peek(self, result);
}

cc_stack_i_t cc_list_stack_interface = {
	.push = push_entry,
	.pop  = pop_entry,
	.peek = peek_entry,
};

static inline int translate_code(int code)
{
	return (code == CC_LIST_EMPTY) ? CC_STACK_EMPTY : code;
}

int cc_list_stack_push(cc_list_stack_t *self, void *data)
{
	return cc_list_insert_head(self->list, data);
}

int cc_list_stack_pop(cc_list_stack_t *self, void **result)
{
	return translate_code(cc_list_remove_head(self->list, result));
}

int cc_list_stack_peek(cc_list_stack_t *self, void **result)
{
	return translate_code(cc_list_get_head(self->list, result));
}

int cc_list_stack_new(cc_list_stack_t **self)
{
	cc_list_stack_t *tmp;
	tmp = cc_alloc(sizeof(*tmp));
	if (tmp == NULL)
		goto fail1;

	tmp->interface = &cc_list_stack_interface;
	if (cc_list_new(&tmp->list))
		goto fail2;

	*self = tmp;
	return 0;
//fail3:
//	cc_list_delete(tmp->list);
fail2:
	cc_free(tmp);
fail1:
	return 1;
}

int cc_list_stack_delete(cc_list_stack_t *self)
{
	if (cc_list_delete(self->list))
		return 1;

	cc_free(self);
	return 0;
}
