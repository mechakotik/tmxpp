#include <gtest/gtest.h>
#include <tmxpp.hpp>

class ClassTest : public testing::TestWithParam<const char*> {
protected:
    ClassTest() { map.parseFromFile(GetParam()); }

    tmx::Map map;
};

INSTANTIATE_TEST_SUITE_P(TiledVersions, ClassTest, testing::Values("assets/class.tmx", "assets/class_1_9.tmx"));

TEST_P(ClassTest, Map) { EXPECT_EQ(map.className(), "world"); }

TEST_P(ClassTest, Tileset) {
    ASSERT_EQ(map.tilesets().size(), 1);
    EXPECT_EQ(map.tilesets()[0].className(), "terrain");
}

TEST_P(ClassTest, Tile) {
    ASSERT_EQ(map.tilesets().size(), 1);
    std::vector<tmx::Tile> tiles = map.tilesets()[0].tiles();
    ASSERT_EQ(tiles.size(), 1);
    EXPECT_EQ(tiles[0].className(), "wall");
}

TEST_P(ClassTest, Layer) {
    ASSERT_EQ(map.layers().size(), 2);
    ASSERT_EQ(map.layers()[0].type(), tmx::Layer::Type::TILE);
    ASSERT_EQ(map.layers()[1].type(), tmx::Layer::Type::OBJECT);
    EXPECT_EQ(map.layers()[0].tileLayer().className(), "ground");
    EXPECT_EQ(map.layers()[1].objectGroup().className(), "spawns");
}

TEST_P(ClassTest, Object) {
    ASSERT_EQ(map.layers().size(), 2);
    ASSERT_EQ(map.layers()[1].type(), tmx::Layer::Type::OBJECT);
    const std::vector<tmx::Object>& objects = map.layers()[1].objectGroup().objects();
    ASSERT_EQ(objects.size(), 2);
    EXPECT_EQ(objects[0].name(), "door");
    EXPECT_EQ(objects[0].className(), "door");

    // Default value
    EXPECT_EQ(objects[1].name(), "none");
    EXPECT_EQ(objects[1].className(), "");
}

TEST_P(ClassTest, ClassProperty) {
    // Tiled saves the members of a class property in a nested properties element.
    ASSERT_EQ(map.property("spawn").type(), tmx::Type::CLASS);
    const tmx::Properties& members = map.property("spawn").classValue();
    ASSERT_EQ(members.property("count").type(), tmx::Type::INT);
    EXPECT_EQ(members.property("count").intValue(), 3);

    // Tiled leaves out the nested properties element when no members are set.
    ASSERT_EQ(map.property("empty").type(), tmx::Type::CLASS);
    EXPECT_EQ(map.property("empty").classValue().properties().size(), 0);
}

TEST_P(ClassTest, PropertyType) {
    EXPECT_EQ(map.property("spawn").propertyType(), "spawn");
    EXPECT_EQ(map.property("facing").propertyType(), "direction");
    EXPECT_EQ(map.property("facing").stringValue(), "north");
    EXPECT_EQ(map.property("spawn").classValue().property("count").propertyType(), "");
}
