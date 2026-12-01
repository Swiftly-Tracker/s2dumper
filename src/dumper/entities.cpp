/************************************************************************************************
 *  S2Dumper is a dumper for various properties of Source2-based games.
 *  Copyright (C) 2026 Sava Andrei-Sebastian and it's contributors
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 ************************************************************************************************/

#include "../app/application.h"
#include "../shared/jsonc.h"
#include "shared.h"

extern Application app;

std::vector<std::string> ProcessEntityClassFlags(uint32_t flags) {
  std::vector<std::string> flagNames;
  if ((flags & ECF_NOT_NETWORKED) != 0)
    flagNames.push_back("non_networkable");
  if ((flags & ECF_ALIAS) != 0)
    flagNames.push_back("alias");
  if ((flags & ECF_SPAWN_GROUP_HANDLE_INVALID) != 0)
    flagNames.push_back("spawngroup_handle_invalid");
  if ((flags & ECF_HAS_REQUIRED_ENTITY_HANDLE) != 0)
    flagNames.push_back("has_required_entityhandle");
  if ((flags & ECF_ALWAYS_SPAWN_ON_CLIENT) != 0)
    flagNames.push_back("always_spawn_on_client");
  if ((flags & ECF_BECOME_SUSPENDED_INSTEAD_OF_DORMANT) != 0)
    flagNames.push_back("become_suspended_instead_of_dormant");
  if ((flags & ECF_ANONYMOUS_ENTITY) != 0)
    flagNames.push_back("anonymous_entity");
  if ((flags & ECF_PRECACHE_NETWORKED_ENTITY_ON_CLIENT) != 0)
    flagNames.push_back("precache_networked_entity_on_client");
  if ((flags & ECF_HAS_ALTERNATE_BASELINES) != 0)
    flagNames.push_back("has_alternate_baselines");
  if ((flags & ECF_ALTERNATE_BASELINES_USE_RECIPIENTS_FILTERS) != 0)
    flagNames.push_back("alternate_baselines_use_recipient_filters");
  if ((flags & ECF_FORCE_WORLDGROUPID) != 0)
    flagNames.push_back("force_worldgroupid");
  return flagNames;
}

void DumpEntitySystem(std::string outputPath) {
  auto entitySystem = app.GetEntitySystem();

  std::map<std::string, CEntityClass *> entityClassesMap;

  FOR_EACH_MAP_FAST(entitySystem->m_entClassesByClassname, i) {
    entityClassesMap[entitySystem->m_entClassesByClassname.Key(i)] =
        entitySystem->m_entClassesByClassname[i];
  }

  nlohmann::json entitySystemJson;

  auto &entityClasses = entitySystemJson["entity_classes"];
  for (auto &[designerName, entityClass] : entityClassesMap) {
    nlohmann::json entry;
    entry["class_name"] = entityClass->m_pClassInfo->m_pszCPPClassname;
    entry["designer_name"] = designerName;
    entry["flags"] = ProcessEntityClassFlags(entityClass->m_flags);
    entityClasses.push_back(entry);
  }

  std::sort(entityClasses.begin(), entityClasses.end(),
            [](const nlohmann::json &a, const nlohmann::json &b) {
              return a["designer_name"].get<std::string>() <
                     b["designer_name"].get<std::string>();
            });

  printf("Dumped %zu entities\n", entityClasses.size());

  WriteJSON(outputPath + "/entities.json", entitySystemJson);
}
