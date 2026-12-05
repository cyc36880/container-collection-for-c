# cc 容器手册

单独构建链接 `cc::cc`，应用包含 `<cc_inc.h>`。集成到 zs_tools 后使用同一分配器。整数状态通常为 0 成功，非零表示失败、空、满或遍历结束。创建函数通过输出指针给出对象。指针容器借用键和值，值容器按元素大小复制字节。所有容器由应用串行访问。

## 数组、排序与分段数组

数组用连续存储换取常量时间索引。调用 `cc_array_new` 获得自有数据，或用 `cc_array_init` 引用对齐且容量足够的应用缓冲区。栈上视图直接结束生命周期。以下尺寸以元素数或字节数表示。

| API | 契约 |
| --- | --- |
| `cc_array_new(out,count,size)`、`cc_array_init(self,data,count,size)` | 分配数组或绑定存储。size 须非零，count 可为零。 |
| `cc_array_delete(self)`、`cc_array_delete_keep_data(self)` | 释放堆数组，后者只释放描述符并保留数据。 |
| `cc_array_get(self,i,out)`、`cc_array_set(self,i,value)` | 拷贝一个元素，非法索引返回 `CC_ARRAY_OUT_OF_RANGE`。 |
| `cc_array_get_ref(self,i,out)` | 输出内部元素地址，数组存储失效时该地址也失效。 |
| `cc_array_get_unsafe`、`cc_array_set_unsafe`、`cc_array_get_ref_unsafe` | 对应无检查版本，要求有效索引及有效缓冲区。 |
| `cc_array_is_valid_index(self,i)` | 返回索引是否在范围内。 |
| `cc_array_swap(self,i,j)`、`cc_array_cmp(self,cmp,i,j)` | 交换或比较两个有效元素。 |
| `cc_array_reverse(self,start,end)` | 反转半开区间，end 超过长度时截到尾部。 |
| `cc_array_sort_quick(self,cmp)`、`cc_array_sort_bubble(self,cmp)` | 就地升序排序。快排不稳定，小区间优先递归以限制栈深。冒泡排序适合短数组并保持等值顺序。 |
| `cc_array_iter_init(iter,array)`、`cc_array_iter_next(iter,item,index)` | 初始化调用方迭代器并返回内部元素地址，index 可省略。 |
| `cc_array_chain_new(out,node_count,elem_size)`、`cc_array_chain_delete(self)` | 创建等容量分段数组或释放全链。 |
| `cc_array_chain_add_elem(self,elem)`、`cc_array_chain_append(self,data,nums)` | 复制元素。批量追加失败前成功写入的前缀仍有效。 |
| `cc_array_chain_to_array(self,out,reserve)` | 拼接成新数组并预留 reserve 个未初始化元素，由调用方删除结果。 |

`cc_array_t.data/elem_nums/elem_size` 是数据起点、元素数和每元素字节数。`cc_array_iter_t.iterator/data/cursor` 是通用迭代表、数组及下一索引。`cc_array_chain_t.node_chain` 管理分段，`cursor/cursor_index` 是当前尾段和写入索引，`total_nums/node_elem_nums/node_elem_size` 是总元素数、每段容量和元素字节数。分段追加避免全量搬移，只有转连续数组时复制全部数据。

## 双向链表与游标

列表使用环形哨兵。节点保存借用的数据指针，头尾操作无需遍历，删除列表只释放节点。指针输出参数须提供存储。迭代期间保持结构稳定。

| API | 契约 |
| --- | --- |
| `cc_list_new(out)`、`cc_list_delete(self)` | 创建和释放链表节点。 |
| `cc_list_insert_head/tail(self,data)`、`cc_list_remove_head/tail(self,out)` | 向两端插入或取出指针，空表返回 `CC_LIST_EMPTY`。 |
| `cc_list_get_head/tail(self,out)` | 读取两端，保留节点。 |
| `cc_list_is_empty(self)`、`cc_list_size(self)` | 空状态与元素数。 |
| `cc_list_concat(left,right)` | 将 right 节点接到 left，right 变为空表且仍需释放。不允许同一张表拼接自身。 |
| `cc_list_to_cc_array(self,out)` | 复制指针到新数组，调用方删除数组。 |
| `cc_list_print(self,direction)` | 调试打印。0 从头到尾，其他值逆向。 |
| `cc_list_iter_init(iter,list,direction)`、`cc_list_iter_next(iter,item,index)` | 遍历，item 指向节点的 data 槽位。 |
| `cc_list_cursor_init(cursor,list,remove_fn)`、`cc_list_cursor_new(out,list,remove_fn)`、`cc_list_cursor_delete(cursor)` | 初始化调用方游标或分配游标，delete 只用于 new 的结果。可选 remove_fn 处理被删节点的值。 |
| `cc_list_cursor_reset(cursor)`、`cc_list_cursor_at_end(cursor)` | 移到首节点，或检查是否位于末尾哨兵。新游标位于哨兵。 |
| `cc_list_cursor_relative_pos(cursor,offset,out)`、`cc_list_cursor_move(cursor,offset)` | 查相对节点或移动游标，负数向前，越界返回 `CC_LIST_CURSOR_MOVE_OUT_OF_RANGE`。 |
| `cc_list_cursor_get(cursor,offset,count,out)` | 将最多 count 个值复制到指针数组。若不足，返回 `CC_LIST_CURSOR_GET_OUT_OF_RANGE`，已写前缀有效。 |
| `cc_list_cursor_insert_before(cursor,offset,data)`、`cc_list_cursor_remove(cursor,offset,count)` | 在相对位置插入或删除一段节点。删除区间不能包括当前节点，remove_fn 拒绝时保留其节点与后缀。 |
| `cc_list_node_insert_before/after(node,data)`、`cc_list_node_remove_before/after(node,out)` | 低层节点操作。调用方维护哨兵约束和列表尺寸，移除目标必须为实际节点。 |
| `cc_list_node_delete_and_next(current,remove_fn)` | 可选清理值后释放已脱链节点并移动指针。 |

`cc_list_t.root` 是哨兵。`cc_list_node_t.prev/next` 是双向链接，联合体 `value.data` 保存借用值，哨兵使用 `value.size`。`cc_list_cursor_t.list/current/remove_fn` 是绑定列表、当前位置、删除回调。`cc_list_iter_t.iterator/list/index/direction/cursor` 是迭代表、列表、已遍历数量、方向与下一节点。

## 栈、队列和环形缓冲

数组栈按值存储，使用 top 表示栈顶边界。链表栈及链表队列保存借用指针并按需分配节点。环形缓冲按值复制，为区分空和满保留一个槽。使用环形缓冲可在初始化之后避免每次收发分配。

| API | 契约 |
| --- | --- |
| `cc_array_stack_new(out,count,size)`、`cc_array_stack_init(self,data)`、`cc_array_stack_delete(self)` | 创建堆对象、绑定数组或释放堆对象及其数据。 |
| `cc_array_stack_push/pop/peek(self,item)` | 压栈、弹栈、读栈顶，item 指向元素大小的存储。 |
| `cc_array_stack_elem_nums/space(self)` | 查询栈内元素数和剩余槽位。 |
| `cc_list_stack_new/delete`、`cc_list_stack_push/pop/peek` | 链表栈的创建、销毁和操作。push 接收借用指针，pop/peek 输出该指针。 |
| `cc_list_queue_new/delete`、`cc_list_queue_enqueue/dequeue/peek` | 链表队列的创建、销毁和先进先出操作。 |
| `cc_ring_new(out,count,size)`、`cc_ring_init(self,data)`、`cc_ring_delete(self)` | 分配 count 个可用槽、绑定含保留槽的数组或销毁堆对象及数据。 |
| `cc_ring_enqueue/dequeue/peek(self,item)` | 写队尾、取队首、读取队首，item 指向足够大的值存储。 |
| `cc_ring_elem_nums/space(self)` | 查询环缓冲中的元素数和剩余可用槽位。 |
| `cc_stack_push/pop/peek`、`cc_queue_enqueue/dequeue/peek` | 泛型分派接口，指针容器使用输出指针槽。按值容器优先用以上具体接口。 |

空满代码为 `CC_STACK_EMPTY/FULL` 与 `CC_QUEUE_EMPTY/FULL`。`cc_stack_i_t.push/pop/peek`、`cc_queue_i_t.enqueue/dequeue/peek` 为对应直接分派函数指针。各对象 `interface` 指向其表，`cc_array_stack_t.data/top` 是后备数组及元素数，`cc_ring_t.data/read_index/write_index` 为后备数组、下一读槽和下一写槽，`cc_list_stack_t.list` 与 `cc_list_queue_t.list` 为底层列表。

## 映射

列表映射逐项比较键，哈希映射把键分到固定数量的桶并在桶内使用列表映射。自定义哈希应确保比较相等的键得到相同哈希值。创建后键对象须保持有效且其比较内容保持稳定。

| API | 契约 |
| --- | --- |
| `cc_list_map_new(out,cmp)`、`cc_hash_map_new(out,bucket_size,cmp,calc_hash)` | 创建映射，可空的比较和哈希回调采用默认实现，桶数必须大于零。 |
| `cc_list_map_delete`、`cc_hash_map_delete` | 删除内部条目和容器，键值指针继续由应用管理。 |
| `cc_map_get(self,key,out)`、`cc_list_map_get`、`cc_hash_map_get` | 查找值，缺键返回 `CC_MAP_KEY_NOT_FOUND`。 |
| `cc_map_set(self,key,value,old_value)`、`cc_list_map_set`、`cc_hash_map_set` | 插入或覆盖，old_value 可空。 |
| `cc_map_set_new`、`cc_list_map_set_new`、`cc_hash_map_set_new` | 只插新键，冲突返回 `CC_MAP_KEY_ALREADY_EXIST`。 |
| `cc_map_del`、`cc_list_map_del`、`cc_hash_map_del` | 删除并转交条目，调用方用 `cc_free` 释放返回的条目。 |
| `cc_list_map_iter_init/next`、`cc_hash_map_iter_init/next` | 以内部顺序遍历，item 返回借用的 `cc_map_item_t *`。 |
| `cc_list_map_print`、`cc_hash_map_print`、`cc_hash_map_print_slot` | 调试打印。可提供条目回调，可按桶打印。 |

`cc_map_i_t.get/set/set_new/del` 是泛型分派表。`cc_map_item_t.key/value` 保存借用指针。`cc_list_map_t.interface/data/cursor/cmp` 是分派表、元素链、查找游标、比较器。`cc_hash_map_t.interface/data/bucket_size/cmp/calc_hash` 是分派表、桶数组、桶数、比较器和哈希器。`cc_list_map_iter_t.iterator/inner_iter` 是迭代表和链表游标，`cc_hash_map_iter_t.iterator/inner_array_iter/inner_list_map_iter/count/is_empty` 为迭代表、桶与条目游标、计数及空状态。

## 二叉树

每个节点保存父子链接及应用值指针。调用 `cc_binary_new(out,parent,data)` 创建单个节点，`cc_binary_insert_left/right(node,data)` 插入并下移原来同侧的子树。`cc_binary_rotate_left/right(start_slot)` 在指定子树根槽位旋转并更新父指针。用 `cc_binary_delete(node)` 递归释放子树节点。深树应考虑递归栈限制。`cc_binary_print(root,depth,print_fn)` 递归打印，回调打印每个值。

`cc_binary_iter_new(out,root,direction)` 分配遍历队列，选择 `CC_TRAVERSE_DEPTH_LEFT/RIGHT` 或 `CC_TRAVERSE_BREADTH_LEFT/RIGHT`。`cc_binary_iter_next(iter,item,index)` 获取节点的 data 槽位和可选序号，遍历错误或结束均为非零。`cc_binary_iter_delete(iter)` 清理迭代存储。遍历期间保留树结构。

`cc_binary_t.parent/left/right/data` 是父节点、左右子节点和值。`cc_binary_iter_t.iterator/tree/queue/index/direction` 是迭代表、树根、候选队列、计数和方向。

## 字符串构造

构造器按固定容量段存储字符。使用 `cc_string_builder_new(out)` 创建，`cc_string_builder_append(self,s,size)` 追加指定字节数，`cc_string_builder_append_str(self,s)` 追加到首个零字节为止。追加失败时已写入前缀保留。`cc_string_builder_to_string(self,out)` 创建 C 字符串副本，调用方用 `cc_free` 释放。`cc_string_builder_delete(self)` 回收分段。 `cc_string_concat(out,n,...)` 一次连接 n 个字符串指针。每个参数须为 char 指针，NULL 参数按空串处理。`cc_string_builder_t.chain` 指向分段数组。

## 通用内存、回调和迭代

- `cc_alloc(size)`、`cc_free(ptr)` 使用当前后端。只释放同后端分配的对象。
- `cc_iter_next(self,item,index)` 调用 `cc_iter_i_t.next`。该回调的类型为 `cc_iter_next_fn_t`，输出由具体迭代器定义。
- `cc_cmp_fn_t(left,right)` 返回负数、零或正数，`cc_hash_fn_t(obj)` 返回哈希值，`cc_delete_fn_t(obj)` 返回 0 表示清理成功。
- `cc_simple_fn_0_t` 无参数无返回值，`cc_simple_fn_1_t` 接受一个指针并无返回值，`cc_simple_fn_2_t` 接受指针并返回整型状态。
- `cc_default_cmp_fn` 按指针转换后的整数比较，`cc_default_hash_fn` 返回指针数值，`cc_address_hash_fn` 混合地址，`cc_str_hash_fn_simple/bkdr` 按 C 字符串内容散列。
- `cc_default_delete_fn` 调用 `cc_free` 后返回 0。`cc_exit_info(code,format,...)` 写调试错误输出，进程继续执行。`cc_debug_print(format,...)` 写并刷新标准输出，`cc_print_n(s,n)` 重复写字符串。
- `CC_WITH_DEFAULT(value,fallback)` 在指针为空时选默认值，避免传带副作用的表达式。`try_reset_double_p(pointer)` 接受泛型指针输出槽，NULL 返回 1，否则清成 NULL 后返回 0。
