#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

#include "btb.h"
#include "hashbtb.h"
#include "predictor.h"

namespace {

void require(bool condition, const std::string& message)
{
	if (!condition) {
		std::cerr << "FAIL: " << message << '\n';
		std::exit(1);
	}
}

template <typename Printable>
std::string render(const Printable& value)
{
	std::ostringstream output;
	output << value;
	return output.str();
}

std::string render(BTB& btb)
{
	std::ostringstream output;
	btb.print(output);
	return output.str();
}

std::string render(HASHBTB& btb)
{
	std::ostringstream output;
	btb.print(output);
	return output.str();
}

void test_fnbt_direction_accounting()
{
	FNBT predictor;

	require(!(predictor + data_t{0x100, 0x120, false, std::nullopt}),
	        "FNBT must predict a forward branch as not taken");
	require(predictor + data_t{0x100, 0x080, true, std::nullopt},
	        "FNBT must predict a backward branch as taken");
	require(!(predictor + data_t{0x100, 0x120, true, std::nullopt}),
	        "FNBT prediction must be independent of actual outcome");

	const std::string statistics = render(predictor);
	require(statistics.find("Accesses 3, Mispredictions 1") != std::string::npos,
	        "FNBT must count total mispredictions");
	require(statistics.find("Forward Branches 2, Forward Mispredictions 1") !=
	                std::string::npos,
	        "FNBT must count forward branches separately");
	require(statistics.find("Backward Branches 1, Backward Mispredictions 0") !=
	                std::string::npos,
	        "FNBT must count backward branches separately");
}

void test_bimodal_counter_training()
{
	Bimodal predictor;
	const data_t taken{0x100, 0x080, true, std::nullopt};
	const data_t not_taken{0x100, 0x080, false, std::nullopt};

	require(!(predictor + taken), "cold bimodal counter must predict not taken");
	require(!(predictor + taken), "weak bimodal counter must predict not taken");
	require(predictor + taken, "trained bimodal counter must predict taken");
	require(predictor + not_taken,
	        "one not-taken result must not immediately reverse a trained counter");
}

void test_btb_learning_and_invalidation()
{
	BTB btb;

	BTB::btb_fill(&btb, 0x100, 0x200, true, 4);
	BTB::btb_fill(&btb, 0x100, 0x200, true, 4);
	BTB::btb_fill(&btb, 0x100, 0x104, false, 4);

	const std::string statistics = render(btb);
	require(statistics.find("Accesses 3") != std::string::npos,
	        "BTB must count accesses");
	require(statistics.find("Misses 1 (0.333333333333)") != std::string::npos,
	        "BTB must hit after learning a target");
	require(statistics.find("Mispredictions 2 (0.666666666667)") !=
	                std::string::npos,
	        "BTB must count a cold miss and changed branch direction");
}

void test_hashbtb_learning()
{
	HASHBTB btb;

	HASHBTB::btb_fill(&btb, 0x180, 0x280, true, 4);
	HASHBTB::btb_fill(&btb, 0x180, 0x280, true, 4);

	const std::string statistics = render(btb);
	require(statistics.find("Accesses 2") != std::string::npos,
	        "hashed BTB must count accesses");
	require(statistics.find("Misses 1 (0.500000000000)") != std::string::npos,
	        "hashed BTB must hit after learning a target");
	require(statistics.find("Mispredictions 1 (0.500000000000)") !=
	                std::string::npos,
	        "hashed BTB must count its cold miss");
}

} // namespace

int main()
{
	test_fnbt_direction_accounting();
	test_bimodal_counter_training();
	test_btb_learning_and_invalidation();
	test_hashbtb_learning();
	std::cout << "All HW2 predictor tests passed\n";
}
