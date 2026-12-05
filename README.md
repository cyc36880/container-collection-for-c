# Container Collection for C

C99 container library with arrays, sorting, lists, hash maps, stacks, queues, binary trees, a ring buffer and a string builder.

```sh
cmake -S . -B build
cmake --build build
```

Include `cc_inc.h` and link `cc::cc`. For standalone builds the default allocator is `malloc`/`free`. Copy `cc_conf_template.h` to an application directory as `cc_conf.h` and pass its location through `CC_CONFIG_DIR` to override allocation. In zs_tools, memory is managed by the parent library.

See the [container API guide](docs/api.md) for usage, ownership, and field descriptions.

Unless the API explicitly copies elements into internal storage, a container stores borrowed pointers. Free removed map items with `cc_free()`, and free caller values according to their ownership. Initialize and access each container in a serialized context. Avoid changing the container while traversing it with an iterator.
