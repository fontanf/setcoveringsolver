#include "setcoveringsolver/instance_builder.hpp"
#include "setcoveringsolver/reduction.hpp"

#include <gtest/gtest.h>
#include <boost/filesystem.hpp>

using namespace setcoveringsolver;
namespace fs = boost::filesystem;

struct ReductionTestParams
{
    fs::path instance_path;
    std::string instance_format;
};

inline std::ostream& operator<<(std::ostream& os, const ReductionTestParams& test_params)
{
    os << test_params.instance_path;
    return os;
}

class ReductionTest: public testing::TestWithParam<ReductionTestParams> { };

TEST_P(ReductionTest, Reduction)
{
    ReductionTestParams test_params = GetParam();
    InstanceBuilder instance_builder;
    instance_builder.read(
            test_params.instance_path.string(),
            test_params.instance_format);
    Instance instance = instance_builder.build();

    Reduction reduction(instance);
    const Instance& reduced_instance = reduction.instance();

    // Every element of the reduced instance must be covered by a set of the
    // reduced instance.
    for (ElementId element_id = 0;
            element_id < reduced_instance.number_of_elements();
            ++element_id) {
        EXPECT_FALSE(reduced_instance.element(element_id).sets.empty());
    }

    // The solution of the reduced instance with all its sets is feasible, so
    // the corresponding solution of the original instance must be feasible.
    Solution reduced_solution(reduced_instance);
    for (SetId set_id = 0;
            set_id < reduced_instance.number_of_sets();
            ++set_id) {
        reduced_solution.add(set_id);
    }
    ASSERT_TRUE(reduced_solution.feasible());
    Solution solution = reduction.unreduce_solution(reduced_solution);
    EXPECT_TRUE(solution.feasible());
}

INSTANTIATE_TEST_SUITE_P(
        SetCoveringSolver,
        ReductionTest,
        testing::ValuesIn(std::vector<ReductionTestParams>{
            {
                // A set with a single neighbor reaches the set folding
                // reduction: it becomes mandatory when a dominated set is
                // removed, and no mandatory set reduction runs before the set
                // folding.
                fs::path("data") / "tests" / "set_folding_single_neighbor" / "instance.txt",
                "orlibrary",
            }, {
                fs::path("data") / "tests" / "all_sets_mandatory" / "instance.txt",
                "orlibrary",
            }, {
                fs::path("data") / "tests" / "all_sets_mandatory_but_one" / "instance.txt",
                "orlibrary",
            }, {
                fs::path("data") / "tests" / "single_set_component" / "instance.txt",
                "orlibrary",
            }}));
