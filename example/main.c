


/*
 * Example to illustare layers.
 * Two bottom layers is fused in a layer combining 
 * the functionality of the bottom layers. 
 */


#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

#define TEST_EMPOLYEES_NAME_LENGHT 256

struct test_employees_object
{
	uint8_t name[TEST_EMPOLYEES_NAME_LENGHT];
	//uint32_t salary;

};

struct test_employees
{
	struct test_employees_object *employee_object;
	uint32_t employee_count;
};

int test_employees_register_remove_latest(
		struct test_employees *employees
		)
{
	if(employees->employee_count > 0)
	{
		uint32_t new_count = employees->employee_count - 1;
		uint32_t new_size = sizeof(struct test_employees_object) * new_count;
		uint32_t old_size = sizeof(struct test_employees_object) * employees->employee_count;

		struct test_employees_object *objects = (struct test_employees_object *)malloc(new_size);
		if(objects == NULL){
			return -1;
		}

		memcpy(objects, employees->employee_object, new_size);

		employees->employee_count--;

		free(employees->employee_object);

		employees->employee_object = objects;
	}
	return 0;
}
int test_employees_register_add_from_stdio(
		struct test_employees *employees
		)
{
	uint32_t new_count = employees->employee_count + 1;

	uint32_t new_size = sizeof(struct test_employees_object) * new_count;
	uint32_t old_size = sizeof(struct test_employees_object) * employees->employee_count;

	struct test_employees_object *objects = (struct test_employees_object *)malloc(new_size);
	if(objects == NULL){
		return -1;
	}

	memcpy(objects, employees->employee_object, old_size);

	employees->employee_count++;

	free(employees->employee_object);

	employees->employee_object = objects;

	printf("Enter empolyee name:");
	char *res = fgets(
			employees->employee_object[employees->employee_count-1].name,
			TEST_EMPOLYEES_NAME_LENGHT,
			stdin
			) ;	

	if(res == NULL){
		return test_employees_register_remove_latest(employees);
	}
	return 0;
}



void test_employees_print(
		struct test_employees *employees
		)
{
	for(uint32_t i = 0; i < employees->employee_count; i++)
	{
		printf("Name: %s \n",employees->employee_object[i].name);
	}

}

#define TEST_INFORMATION_CONTENT_LENGTH 512
struct test_information_object
{
	uint8_t info[TEST_INFORMATION_CONTENT_LENGTH];
};

struct test_information
{
	struct test_information_object *information_object;
	uint32_t information_count;
};

int test_information_register_remove_latest(
		struct test_information *information
		)
{
	if(information->information_count > 0)
	{
		uint32_t new_count = information->information_count - 1;
		uint32_t new_size = sizeof(struct test_information_object) * new_count;
		uint32_t old_size = sizeof(struct test_information_object) * information->information_count;

		struct test_information_object *objects = (struct test_information_object *)malloc(new_size);
		if(objects == NULL){
			return -1;
		}

		memcpy(objects, information->information_object, new_size);

		information->information_count--;

		free(information->information_object);

		information->information_object = objects;
	}
	return 0;
}


int test_information_register_add_from_stdio(
		struct test_information *information
		)
{
	uint32_t new_count = information->information_count + 1;

	uint32_t new_size = sizeof(struct test_information_object) * new_count;
	uint32_t old_size = sizeof(struct test_information_object) * information->information_count;

	struct test_information_object *objects = (struct test_information_object *)malloc(new_size);
	if(objects == NULL){
		return -1;
	}

	memcpy(objects, information->information_object, old_size);

	information->information_count++;

	free(information->information_object);

	information->information_object = objects;

	printf("Enter info name:");
	char *res = fgets(
			information->information_object[information->information_count-1].info,
			TEST_INFORMATION_CONTENT_LENGTH,
			stdin
			) ;	

	if(res == NULL){
		return test_information_register_remove_latest(information);
	}
	return 0;
}

void test_information_print(
		struct test_information *information
		)
{
	for(uint32_t i = 0; i < information->information_count; i++)
	{
		printf("Name: %s \n",information->information_object[i].info);
	}

}

/*
 * Both strcutures in the struct are considered layers on their own.
 * Layer 1 fuses the functionality togheter 
 *
 * It should be possible to extend the layer with more 
 * sublayers without neededing to rewite much of the code 
 * interacting with the dependet layer. 
 */

struct test_dependent_layer{
	struct test_employees employees;
	struct test_information information;
};

int test_dependent_layer_register_entity(
		struct test_dependent_layer *layer
		)
{
	int result = -1;

	result = test_employees_register_add_from_stdio(&layer->employees);
	if(result < 0){
		return -1;	
	}
	result = test_information_register_add_from_stdio(&layer->information);
	if(result < 0)
	{
		result = test_employees_register_remove_latest(&layer->employees);
		return -1;	
	}


	return 0;
}

int test_dependent_layer_print(
		struct test_dependent_layer *layer
		)
{
	int result = -1;
	
	/* There are two ways of printing 
	 * The first is to call the functions and ignore 
	 * the relationship betwwen the objects in 
	 * information and employee.
	 *
	 * The other is to combine them in a nice 
	 * way. If the code is correctly written 
	 * should there be pairs.
	 *
	 * The catch is that everything should be layers
	 * and combining two or more layers should be avoided. 
	 * There should always be a subplayer. 
	 */
	
	if(layer->information.information_count != layer->employees.employee_count){
		/* Fatal program misstake */
		return -1;
	}

	for(uint32_t i = 0; i < layer->employees.employee_count; i++)
	{
		printf("%s\n", layer->employees.employee_object[i].name);
		printf("%s\n", layer->information.information_object[i].info);
	}



	return 0;
}

struct some_layer
{
	/* random data in layer */
	uint8_t data[32];
};

struct test_test_check
{
	uint32_t test_employee_check_count;
	uint32_t test_information_check_count;
};

struct test_test_check test_test_check_op(
		struct test_information *information,
	      	struct test_employees *employee)
{
	/*
	 * FInd substring test in information and employee elements 
	 * and increase counter. DO something with layer some_layer. 
	 */

}

int main(int args, char *argv[])
{
	struct test_dependent_layer layer_1 = {};		
	while(1){
		int result = test_dependent_layer_register_entity(&layer_1);
		if(result < 0){
			break;
		}


		result = test_dependent_layer_print(&layer_1);
		if(result < 0){
			break;
		}
	}	


	return 0;
}

