#include <assist/dsl/BlockDSL.h>
#include <assist/core/ObjectFactory.h>

namespace assist::dsl {

int CollisionAlgorithmDSLClass = core::ObjectFactory::RegisterObject()
.add< BlockDSL >();


}
