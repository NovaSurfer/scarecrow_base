//
// Created by novasurfer on 02/10/2025
//

#ifndef SC_SPARSE_SET_H
#define SC_SPARSE_SET_H

#include "ecs/entity.h"
#include "memory.h"
#include "typeutils.h"
#include "vec.h"

struct allocator;

namespace sc
{
    inline constexpr size_t SC_SPARSE_SET_PAGE {4096};

    template <typename T>
    class sparse_set
    {
        SC_requires_unsigned(T);

    public:
        constexpr sparse_set() = delete;
        constexpr explicit sparse_set(allocator& alloc);
        ~sparse_set();

        constexpr void add(T item);
        constexpr bool remove(T item);
        constexpr const vec<T>& get_dense() const;
        constexpr size_t get_item_index(T item) const;

        constexpr void resize(size_t new_size);
        constexpr void clear();

        constexpr bool has(T item) const;
        [[nodiscard]] constexpr bool empty() const;
        [[nodiscard]] constexpr size_t len() const;
        [[nodiscard]] constexpr size_t capacity() const;

    private:
        vec<T> dense;
        vec<size_t*> sparse;
    };

    template <typename T>
    sparse_set<T>::~sparse_set()
    {
        clear();
    }

    template <typename T>
    constexpr sparse_set<T>::sparse_set(allocator& alloc)
        : dense {alloc}
        , sparse {alloc}
    { }

    template <typename T>
    constexpr void sparse_set<T>::add(T item)
    {
        if(has(item)) {
            return;
        }

        const size_t pos = entity::index_of_id(item);
        const size_t page = pos / SC_SPARSE_SET_PAGE;
        const size_t slot_in_page = pos % SC_SPARSE_SET_PAGE;

        if(page >= sparse.len()) {
            // resize sparse array to the new int that we just stored
            // to know later at what index it was stored inside dense array
            const size_t old_size = sparse.len();
            sparse.resize(page + 1);

            for(size_t i = old_size; i < sparse.len(); ++i) {
                sparse[i] = nullptr;
            }
        }

        if(!sparse[page]) {
            sparse[page] =
                static_cast<size_t*>(mem::alloc_aligned(sizeof(size_t) * SC_SPARSE_SET_PAGE));
            for(size_t i = 0; i < SC_SPARSE_SET_PAGE; ++i) {
                sparse[page][i] = size_t(-1);
            }
        }

        sparse[page][slot_in_page] = dense.len();
        dense.push(item);
    }

    template <typename T>
    constexpr bool sparse_set<T>::remove(T item)
    {
        const size_t pos = entity::index_of_id(item);
        const size_t page = pos / SC_SPARSE_SET_PAGE;
        const size_t slot_in_page = pos % SC_SPARSE_SET_PAGE;

        if(!has(item)) {
            return false;
        }

        const size_t dense_index = sparse[page][slot_in_page];
        const size_t dense_length = dense.len() - 1;
        const T dense_last_item = dense[dense_length];

        // last element = element to remove
        dense[dense_length] = dense[dense_index];
        // set that slot to what was the last item
        dense[dense_index] = dense_last_item;
        // remove last element
        dense.pop_back();

        if(dense_index != dense_length) {
            const size_t last_item_pos = entity::index_of_id(dense_last_item);
            const size_t last_item_page = last_item_pos / SC_SPARSE_SET_PAGE;
            const size_t last_item_slot_in_page = last_item_pos % SC_SPARSE_SET_PAGE;
            sparse[last_item_page][last_item_slot_in_page] = dense_index;
        }

        sparse[page][slot_in_page] = size_t(-1);

        return true;
    }

    template <typename T>
    constexpr const vec<T>& sparse_set<T>::get_dense() const
    {
        return dense;
    }

    template <typename T>
    constexpr void sparse_set<T>::resize(size_t new_size)
    {
        dense.resize(new_size);
        sparse.resize(new_size);
    }

    // TODO: fix + uncomment test case
    // template <typename T>
    // constexpr void sparse_set<T>::shrink_to_fit()
    // {
    //     dense.shrink_to_fit();
    //     sparse.shrink_to_fit();
    // }

    template <typename T>
    constexpr void sparse_set<T>::clear()
    {
        dense.clear();
        for(size_t i = 0; i < sparse.len(); ++i) {
            if(size_t* sparse_page = sparse[i]) {
                mem::dealloc_aligned(sparse_page);
                sparse_page = nullptr;
            }
        }
        sparse.clear();
    }

    template <typename T>
    constexpr bool sparse_set<T>::has(T item) const
    {
        const size_t pos = entity::index_of_id(item);
        const size_t page = pos / SC_SPARSE_SET_PAGE;
        const size_t slot_in_page = pos % SC_SPARSE_SET_PAGE;

        if(page >= sparse.len()) {
            return false;
        }

        // page is not yet allocated
        if(!sparse[page]) {
            return false;
        }

        const size_t dense_index = sparse[page][slot_in_page];

        if(dense_index == size_t(-1)) {
            return false;
        }

        if(dense_index >= dense.len()) {
            return false;
        }

        return dense[dense_index] == item;
    }

    template <typename T>
    constexpr bool sparse_set<T>::empty() const
    {
        return dense.empty();
    }

    template <typename T>
    constexpr size_t sparse_set<T>::len() const
    {
        return dense.len();
    }

    template <typename T>
    constexpr size_t sparse_set<T>::capacity() const
    {
        return dense.capacity();
    }

    // TODO: write test
    template <typename T>
    constexpr size_t sparse_set<T>::get_item_index(T item) const
    {
        const size_t pos = entity::index_of_id(item);
        const size_t page = pos / SC_SPARSE_SET_PAGE;
        const size_t slot_in_page = pos % SC_SPARSE_SET_PAGE;

        if(page >= sparse.capacity() || !sparse[page]) {
            return size_t(-1);
        }

        const size_t dense_index = sparse[page][slot_in_page];
        if(dense_index == size_t(-1) || dense[dense_index] != item) {
            return size_t(-1);
        }

        return dense_index;
    }

} // namespace sc

#endif // SC_SPARSE_SET_H
