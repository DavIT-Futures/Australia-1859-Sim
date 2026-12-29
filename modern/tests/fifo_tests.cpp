#include <type_traits>
#include "kolejka.h"
#include "krolik.h"
#include "Lis.h"
#include "Simulation.h"

namespace {

int test_fifo_preserves_insertion_order_and_size() {
    FIFO queue;
    if (!queue.empty() || queue.size() != 0) {
        return 1;
    }

    queue.push(10, 20, 1);
    queue.push(30, 40, 2);
    if (queue.empty() || queue.size() != 2) {
        return 2;
    }

    int x = 0, y = 0, c = 0;
    queue.pop(x, y, c);
    if (x != 10 || y != 20 || c != 1 || queue.size() != 1) {
        return 3;
    }

    queue.pop(x, y, c);
    if (x != 30 || y != 40 || c != 2 || !queue.empty() || queue.size() != 0) {
        return 4;
    }

    return 0;
}

int test_fifo_clear_empties_queue_and_allows_reuse() {
    FIFO queue;
    queue.push(1, 2, 3);
    queue.push(4, 5, 6);
    queue.clear();

    if (!queue.empty() || queue.size() != 0) {
        return 10;
    }

    int x = 99, y = 98, c = 97;
    queue.pop(x, y, c);
    if (x != 99 || y != 98 || c != 97 || !queue.empty() || queue.size() != 0) {
        return 11;
    }

    queue.push(7, 8, 9);
    if (queue.empty() || queue.size() != 1) {
        return 12;
    }

    queue.pop(x, y, c);
    if (x != 7 || y != 8 || c != 9 || !queue.empty() || queue.size() != 0) {
        return 13;
    }

    return 0;
}

int test_fifo_handles_interleaved_drain_and_refill_cycles() {
    FIFO queue;
    queue.push(-5, 0, 11);
    int x = 0, y = 0, c = 0;
    queue.pop(x, y, c);
    if (x != -5 || y != 0 || c != 11 || !queue.empty() || queue.size() != 0) {
        return 20;
    }

    queue.push(100, -200, 3);
    queue.push(400, 500, -4);
    if (queue.empty() || queue.size() != 2) {
        return 21;
    }

    queue.pop(x, y, c);
    if (x != 100 || y != -200 || c != 3 || queue.size() != 1) {
        return 22;
    }

    queue.pop(x, y, c);
    if (x != 400 || y != 500 || c != -4 || !queue.empty() || queue.size() != 0) {
        return 23;
    }

    return 0;
}

int test_fifo_preserves_order_across_large_batch() {
    FIFO queue;
    constexpr int batch_size = 256;

    for (int i = 0; i < batch_size; ++i) {
        queue.push(i, i * 2, i % 7);
    }

    if (queue.empty() || queue.size() != static_cast<std::size_t>(batch_size)) {
        return 30;
    }

    int x = 0, y = 0, c = 0;
    for (int i = 0; i < batch_size; ++i) {
        queue.pop(x, y, c);
        if (x != i || y != i * 2 || c != (i % 7)) {
            return 31;
        }
        if (queue.size() != static_cast<std::size_t>(batch_size - i - 1)) {
            return 32;
        }
    }

    if (!queue.empty() || queue.size() != 0) {
        return 33;
    }

    return 0;
}

int test_fifo_handles_single_element_cycles_and_empty_operations() {
    FIFO queue;
    queue.clear();
    if (!queue.empty() || queue.size() != 0) {
        return 40;
    }

    int x = -1, y = -2, c = -3;
    queue.pop(x, y, c);
    if (x != -1 || y != -2 || c != -3 || !queue.empty() || queue.size() != 0) {
        return 41;
    }

    for (int i = 1; i <= 16; ++i) {
        queue.push(i, -i, i + 10);
        if (queue.empty() || queue.size() != 1) {
            return 42;
        }
        queue.pop(x, y, c);
        if (x != i || y != -i || c != i + 10 || !queue.empty() || queue.size() != 0) {
            return 43;
        }
    }

    return 0;
}

int test_animal_models_initialize_default_biological_parameters() {
    Krolik rabbit;
    if (rabbit.x != 0.0f || rabbit.y != 0.0f || rabbit.zoladek != 0.0f) {
        return 50;
    }
    if (rabbit.index != -1 || !rabbit.plec || rabbit.wiek != 0 || rabbit.ciaza != -1) {
        return 51;
    }
    if (rabbit.pamiec_trawy[0] != -1 || rabbit.pamiec_trawy[1] != -1) {
        return 52;
    }
    if (rabbit.pojemnoscZ != 100.0f || rabbit.vk != 0.5f || rabbit.kes != 64.0f || rabbit.metabolizm != 4.0f) {
        return 53;
    }
    if (rabbit.glod != 60.0f || rabbit.starving != 20.0f || rabbit.wielkosc != 1.0f || rabbit.plod != nullptr) {
        return 54;
    }

    Lis fox;
    if (fox.index != -1 || !fox.plec || fox.wiek != 0 || fox.ciaza != -1) {
        return 55;
    }
    if (fox.pojemnoscZ != 2000.0f || fox.vl != 1.0f || fox.metabolizm != 3.0f) {
        return 56;
    }
    if (fox.glod != 1000.0f || fox.wielkosc != 1.0f || fox.plod != nullptr) {
        return 57;
    }

    return 0;
}

int test_embryo_models_and_pregnancy_link_defaults() {
    PlodK rabbit_embryo;
    if (rabbit_embryo.glod != 60.0f || rabbit_embryo.starving != 20.0f || rabbit_embryo.wielkosc != 1.0f) {
        return 60;
    }

    PlodL fox_embryo;
    if (fox_embryo.glod != 1000.0f || fox_embryo.wielkosc != 1.0f) {
        return 61;
    }

    Krolik rabbit;
    rabbit.plec = false;
    rabbit.ciaza = 30;
    rabbit.plod = &rabbit_embryo;
    if (rabbit.plec || rabbit.ciaza != 30 || rabbit.plod != &rabbit_embryo || rabbit.plod->glod != 60.0f) {
        return 62;
    }

    Lis fox;
    fox.plec = false;
    fox.ciaza = 52;
    fox.plod = &fox_embryo;
    if (fox.plec || fox.ciaza != 52 || fox.plod != &fox_embryo || fox.plod->glod != 1000.0f) {
        return 63;
    }

    return 0;
}

int test_simulation_grid_bounds_check() {
    if (!Simulation::isInBounds(0, 0) || !Simulation::isInBounds(Simulation::SZER - 1, Simulation::WYS - 1)) {
        return 70;
    }
    if (Simulation::isInBounds(-1, 0) || Simulation::isInBounds(0, -1)) {
        return 71;
    }
    if (Simulation::isInBounds(Simulation::SZER, 0) || Simulation::isInBounds(0, Simulation::WYS)) {
        return 72;
    }
    if (!Simulation::isInBounds(Simulation::SZER / 2, Simulation::WYS / 2)) {
        return 73;
    }

    return 0;
}

int test_simulation_island_stats_and_grid_constants_defaults() {
    if (Simulation::SZER != 500 || Simulation::WYS != 400 || Simulation::SLONA != 40) {
        return 80;
    }

    Simulation::IslandStats stats;
    if (stats.totalGrass != 0 || stats.maxGrass != 0 || stats.grassPercent != 0.0f) {
        return 81;
    }
    if (stats.landCells != 0 || stats.greenCells != 0) {
        return 82;
    }

    Simulation::RGBColor color{ 12, 34, 56 };
    if (color.r != 12 || color.g != 34 || color.b != 56) {
        return 83;
    }

    return 0;
}

int test_fifo_is_non_copyable_and_zwierze_defaults_hold() {
    if (std::is_copy_constructible_v<FIFO> || std::is_copy_assignable_v<FIFO>) {
        return 90;
    }
    if (!std::is_base_of_v<Zwierze, Krolik> || !std::is_base_of_v<Zwierze, Lis>) {
        return 91;
    }

    Zwierze base_animal;
    if (base_animal.x != 0.0f || base_animal.y != 0.0f || base_animal.zoladek != 0.0f ||
        base_animal.status != 0 || base_animal.index != -1 || !base_animal.plec ||
        base_animal.wiek != 0 || base_animal.ciaza != -1) {
        return 92;
    }

    return 0;
}

int test_fifo_preserves_negative_and_zero_values_across_reordered_cycles() {
    FIFO queue;
    queue.push(0, 0, 0);
    queue.push(-42, 108, -999);
    queue.push(500, 400, 40);

    int x = -1, y = -1, c = -1;
    queue.pop(x, y, c);
    if (x != 0 || y != 0 || c != 0 || queue.size() != 2) {
        return 100;
    }

    queue.push(77, -88, 15);
    queue.pop(x, y, c);
    if (x != -42 || y != 108 || c != -999 || queue.size() != 2) {
        return 101;
    }

    queue.pop(x, y, c);
    if (x != 500 || y != 400 || c != 40 || queue.size() != 1) {
        return 102;
    }

    queue.pop(x, y, c);
    if (x != 77 || y != -88 || c != 15 || !queue.empty() || queue.size() != 0) {
        return 103;
    }

    return 0;
}

} // namespace

int main() {
    if (int rc = test_fifo_preserves_insertion_order_and_size(); rc != 0) {
        return rc;
    }
    if (int rc = test_fifo_clear_empties_queue_and_allows_reuse(); rc != 0) {
        return rc;
    }
    if (int rc = test_fifo_handles_interleaved_drain_and_refill_cycles(); rc != 0) {
        return rc;
    }
    if (int rc = test_fifo_preserves_order_across_large_batch(); rc != 0) {
        return rc;
    }
    if (int rc = test_fifo_handles_single_element_cycles_and_empty_operations(); rc != 0) {
        return rc;
    }
    if (int rc = test_animal_models_initialize_default_biological_parameters(); rc != 0) {
        return rc;
    }
    if (int rc = test_embryo_models_and_pregnancy_link_defaults(); rc != 0) {
        return rc;
    }
    if (int rc = test_simulation_grid_bounds_check(); rc != 0) {
        return rc;
    }
    if (int rc = test_simulation_island_stats_and_grid_constants_defaults(); rc != 0) {
        return rc;
    }
    if (int rc = test_fifo_is_non_copyable_and_zwierze_defaults_hold(); rc != 0) {
        return rc;
    }
    return test_fifo_preserves_negative_and_zero_values_across_reordered_cycles();
}
