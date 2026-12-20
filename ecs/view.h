//
// Created by max on 5/4/23.
//

#ifndef SCARECROW2D_VIEW_H
#define SCARECROW2D_VIEW_H

#include "component.h"
#include "ecs/entity.h"
#include "sparse_set.h"
#include "tuple.h"
#include "typeutils.h"

namespace sc
{

    template <typename... Cs>
    class basic_view
    {
        static_assert(sizeof...(Cs) > 0, "basic_view needs at least one component");

        static constexpr size_t N {sizeof...(Cs)};
        static constexpr size_t NPOS {static_cast<size_t>(-1)};

        template <typename T>
        using base_t = remove_const_volatile_t<remove_reference_t<T>>;

        using index_array = arr<size_t, N>;

        class iter
        {
            const basic_view* v;
            // dense of the leading pool (so we don't need v->pools[v->leading]
            const vec<entity_id>* lead {};
            // dense index of the currect entity in each pool
            index_array idx_arr {};
            size_t i {};

            constexpr void next()
            {
                // const auto& d = v->pools[v->leading]->get_dense();
                const size_t n = lead->len();
                while(i < n) {
                    entity_id e {(*lead)[i]};
                    if(v->resolve(e, i, idx_arr)) {
                        break;
                    }
                    ++i;
                }
            }

        public:
            using value_type = tuple<entity_id, reference_wrapper<Cs>...>;
            iter() = default;
            iter(const basic_view* view, const size_t idx)
                : v {view}
                , lead {&view->pools[view->leading]->get_dense()}
                , i {idx}
            {
                next();
            }

            iter& operator++()
            {
                ++i;
                next();
                return *this;
            }

            bool operator!=(const iter& lhs) const
            {
                return i != lhs.i;
            }

            value_type operator*() const
            {
                entity_id e {(*lead)[i]};
                return {e, v->template comp<Cs>(idx_arr)...};
            }
        };

    public:
        constexpr basic_view(arr<const sparse_set<entity_id>*, sizeof...(Cs)> in_pools,
                             tuple<component_manager<base_t<Cs>>*...> in_stores)
            : pools {in_pools}
            , stores {sc::move(in_stores)}
            , leading {pick_leading()}
        { }

        iter begin() const
        {
            return {this, 0};
        }

        iter end() const
        {
            return {this, pools[leading]->get_dense().len()};
        }

    private:
        [[nodiscard]] size_t pick_leading() const
        {
            std::size_t best {0};
            for(size_t i = 1; i < sizeof...(Cs); ++i) {
                if(pools[i]->get_dense().len() < pools[best]->get_dense().len()) {
                    best = i;
                }
            }
            return best;
        }

        [[nodiscard]] constexpr bool resolve(entity_id e, size_t lead_idx, index_array& out) const
        {
            for(size_t p = 0; p < N; ++p) {
                if(p == leading) {
                    out[p] = lead_idx;
                    continue;
                }

                // if pools where initialized with the same order
                // entity will have the same index
                const vec<entity_id>& pool_dense = pools[p]->get_dense();
                if(lead_idx < pool_dense.len() && pool_dense[lead_idx] == e) {
                    out[p] = lead_idx;
                    continue;
                }
                const size_t k = pools[p]->get_item_index(e);
                if(k == NPOS) {
                    return false;
                }
                out[p] = k;
            }
            return true;
        }

        template <typename T>
        constexpr reference_wrapper<T> comp(const index_array& idx) const
        {
            constexpr size_t I = type_index_v<T, Cs...>();
            return {stores.template get<I>()->at(idx[I])};
        }

        arr<const sparse_set<entity_id>*, sizeof...(Cs)> pools;
        tuple<component_manager<base_t<Cs>>*...> stores;
        size_t leading;
    };

} // namespace sc

#endif // SCARECROW2D_VIEW_H
