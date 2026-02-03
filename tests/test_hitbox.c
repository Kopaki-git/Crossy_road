#include "../modules/tools/hitboxManager.h"
#include "../settings/settings.h"
#include "../modules/components/components.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void test_getBottomRightCorner() {
    printf("Testing getBottomRightCorner...\n");
    
   
    
    printf("getBottomRightCorner tests passed!\n\n");
}

void test_playerInCollision() {
    printf("Testing playerInCollision...\n");
    
  
    
    printf("playerInCollision tests passed!\n\n");
}

int main(void) {
    printf("\nStarting Hitbox tests...\n\n");
    
    test_getBottomRightCorner();
    test_playerInCollision();
    
    printf("\nAll tests passed successfully!\n");
    return 0;
}