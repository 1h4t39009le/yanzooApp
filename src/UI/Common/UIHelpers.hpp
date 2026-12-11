#pragma once

#include <QList>
#include <type_traits>

namespace UiHelpers {

// Преобразует список Src в список Dst. Необязательный pred — фильтр:
// элементы, для которых он вернул false, в результат не попадают.
template <typename Dst, typename Src, typename Parse, typename Pred = std::nullptr_t>
void fillParsed(QList<Dst>& out,
                const QList<Src>& src,
                Parse parse,
                Pred pred = {})
{
    out.clear();
    out.reserve(src.size());

    for (const Src& item : src) {
        if constexpr (!std::is_same_v<Pred, std::nullptr_t>) {
            if (!pred(item)) {
                continue;
            }
        }
        out.emplaceBack(parse(item));
    }
}

} // namespace UiHelpers
