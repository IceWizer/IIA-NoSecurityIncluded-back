#include "oatpp/orm/SchemaMigration.hpp"
#include "oatpp/orm/DbClient.hpp"
#include "oatpp/macro/codegen.hpp"

#include OATPP_CODEGEN_BEGIN(DbClient) ///< Begin code-gen section

class MigrationClient : public oatpp::orm::DbClient {
public:

  MigrationClient(const std::shared_ptr<oatpp::orm::Executor>& executor)
    : oatpp::orm::DbClient(executor)
  {
    int version = 1;
    oatpp::orm::SchemaMigration migration(executor); 
    migration.addFile(version++, DATABASE_MIGRATIONS "/001_init.sql");
    migration.migrate();
  }
};

#include OATPP_CODEGEN_END(DbClient) ///< End code-gen section
