#include "pch.h"
#include "BlenderSceneParser.h"

#include <fstream>
#include <regex>
#include <json.hpp>

#include "GameObject.h"

#include "App.h"

namespace nam
{
    static int TexturesLoaded = 0;
    inline void MakeCustomGeometry(
        Vector<float> vertices,
        Vector<u32> indices,
        Mesh* p_mesh
    )
    {
        size_t vertexCount = vertices.size() / 5;

        Vector<Vertex>& meshVertices = p_mesh->m_vertices;
        Vector<u32>& meshIndices = p_mesh->m_indices;

        meshVertices.resize(vertexCount);

        for (size_t i = 0; i < vertexCount; i++)
        {
            size_t vIndex = i * 5;
            Vertex v;
            v.m_pos = {
                vertices[vIndex],
                vertices[vIndex + 2],
                vertices[vIndex + 1]
            };

            v.m_normal = { 0.f, 0.f, 0.f }; // it's not right but it will stay like this for now

            v.m_uv = {
                vertices[vIndex + 3],
                1.f - vertices[vIndex + 4]
            };

            meshVertices[i] = v;
        }

        meshIndices.resize(indices.size());
        size_t reverseIndice = indices.size() - 1;
        for (size_t i = 0; i < indices.size(); ++i)
            meshIndices[reverseIndice - i] = indices[i];

        p_mesh->UpdateMinMaxBounds();
        p_mesh->UpdateCenterExtend();
        p_mesh->ComputeNormals();
    }

    std::vector<GameObject*> BlenderSceneParser::Load(std::wstring jsonPath, size tagScene)
    {
        App* p_app = APP;
        Scene* p_scene = SCENE_MANAGER.GetScene(tagScene);

        if (p_scene == nullptr)
            return {};

        std::ifstream f(jsonPath);
        nlohmann::json data;

        try {
            data = nlohmann::json::parse(f);
        }
        catch (const std::exception& e) {
            Print("Error JSON: ", e.what());
            return {};
        }

        std::regex patternPhysic("^[^_]*P");
        std::regex patternCollider("^[^_]*C");

        Vector<GameObject*> allCreatedObj;

        for (auto& obj : data)
        {
            std::string type = obj.value("t", "NONE");
            if (type != "MESH")
                continue;

            std::string name = obj.value("n", "Unnamed");
            bool hasPhysic = std::regex_search(name, patternPhysic);
            bool hasCollider = std::regex_search(name, patternCollider);

            std::string baseColorTex = "";

            XMFLOAT3 position = {};
            XMFLOAT4 rotation = {};
            XMFLOAT3 scale = {};

            if (obj.contains("tx"))
            {
                auto& tex = obj["tx"];

                if (tex.contains("Base Color"))
                    baseColorTex = tex["Base Color"].get<std::string>();
            }

            if (obj.contains("p"))
            {
                position.x = obj["p"][0];
                position.y = obj["p"][2];
                position.z = obj["p"][1];
            }

            if (obj.contains("r"))
                rotation = { obj["r"][0], obj["r"][2], obj["r"][1], obj["r"][3] };
            else
                rotation = { 0.f, 0.f, 0.f, 0.f };

            if (obj.contains("s"))
                scale = { obj["s"][0], obj["s"][2], obj["s"][1] };
            else
                scale = { 1.f, 1.f, 1.f };

            //TODO Create specific semantics to create derived classes
            GameObject* p_currentGO = p_scene->CreateGameObject<GameObject>();

            p_currentGO->mp_transform->SetWorldPosition(position);
            p_currentGO->mp_transform->SetWorldRotation(rotation);
            p_currentGO->mp_transform->SetWorldScale(scale);

            std::vector<float> vertices;
            std::vector<uint32_t> indices;

            if (obj.contains("m"))
            {
                auto& mesh = obj["m"];

                if (mesh.contains("v"))
                    vertices = mesh["v"].get<Vector<float>>();

                if (mesh.contains("i"))
                    indices = mesh["i"].get<Vector<u32>>();
            }

            p_currentGO->AddComponent(MeshRendererComponent());

            MeshRendererComponent& meshComp = p_currentGO->GetComponent<MeshRendererComponent>();
            Mesh* p_mesh = meshComp.CreateMeshInstance();
            MakeCustomGeometry(vertices, indices, p_mesh);

            if (!baseColorTex.empty())
            {
                size index = baseColorTex.size();
                baseColorTex = baseColorTex.substr(0, index - 3);
                baseColorTex += std::string("dds");

                std::wstring pathColor(baseColorTex.begin(), baseColorTex.end());

                int textureOffset = (MAX_TEXTURES - 3) - TexturesLoaded;
                TexturesLoaded++;

                p_app->LoadTexture(pathColor, textureOffset, true);
                p_mesh->SetTexture(textureOffset);
            }

                p_currentGO->AddBoxCollider(0);

                PhysicComponent pc;
                pc.m_bounciness = 0.f;
                pc.m_useGravity = false;
                pc.m_isKinematic = true;

                p_currentGO->AddComponent(pc);
     
    
            allCreatedObj.push_back(p_currentGO);
        }

        return allCreatedObj;
    }
}
