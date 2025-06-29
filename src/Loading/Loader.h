//
// Created by Jari on 17/03/2025.
//

#ifndef LOADER_H
#define LOADER_H

#include <magique/core/Types.h>

using namespace magique;

struct EntityLoader final : ITask<AssetContainer>
{
    public:
    void execute(AssetContainer& res) override;

    private:
    static void LoadEntities(int radius);
};



#endif //LOADER_H
