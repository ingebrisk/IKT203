# "ON" = build Option 1, "OFF" = build Option 2.
option(BUILD_CATEGORY_3_OPTION_1 "Build Assignment-Category 3 Option 1 (Standard)" OFF)

add_executable(Category-3
    main.cpp
)

# Conditionally add the correct source file
if(BUILD_CATEGORY_3_OPTION_1)
    # If ON, add option1.cpp and define 'ASSIGNMENT_OPTION=1' for C++
    target_sources(Category-3
      PRIVATE
        "Option-1/app.cpp" 
        "Option-1/app.h"
    )
    target_compile_definitions(Category-3 PRIVATE "CATEGORY_3_OPTION=1")
else()
    # If OFF, add option2.cpp and define 'ASSIGNMENT_OPTION=2' for C++
    target_sources(Category-3
      PRIVATE
        "Option-2/app.cpp"
        "Option-2/app.h"
        "Option-2/TCalculatorApp.cpp"
        "Option-2/TCalculatorApp.h"
        "Option-2/TExpressionTree.cpp"
        "Option-2/TExpressionTree.h"
        "Option-2/TExpressionParser.cpp"
        "Option-2/TExpressionParser.h"
        "Option-2/TExpressionNode.h"
        "Option-2/TTokenizer.cpp"
        "Option-2/TTokenizer.h"
        "Option-2/TToken.h"
        "Option-2/TSymbolTable.cpp"
        "Option-2/TSymbolTable.h"
        "Option-2/TVariable.h"
        "Option-2/TAVLTree.h"
        "Option-2/TMathOperations.cpp"
        "Option-2/TMathOperations.h"
        "Option-2/TCalculatorError.h"
        "Option-2/TStack.h"
        "Option-2/TQueue.h"

    )
    target_compile_definitions(Category-3 PRIVATE "CATEGORY_3_OPTION=2")
endif()

target_link_libraries(Category-3 PRIVATE StructureReader)
target_link_libraries(Category-3 PUBLIC DebugUtils)


add_custom_command(TARGET Category-3 POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E echo "Category-3 post-build step, add any additional commands here if needed..."
)
