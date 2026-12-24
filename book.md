#Structured C 

##Introduction
This guide is about naming and structuring a program. It is applicable in other languages than C.

##Naming

###Structures and functions
Usually there are a a context.


prefix_struct_name
{
    content
}

With substructures with data related to the context.



prefix_struct_name_suffix
{
    content
}



The functions operate on the data in the structures 
and have following naming convention.


prefix_struct_name_function_name_operation

###Variables

The suffix length or count is reserved for number of elements and size is reserved for bytes. 

##Functions
There are no absolute truth about how the arguments 
to a funcstion should be organized. But for the 
purpose of consistency is it defined. 

return_value = function(input_1, input_2,..., output_1, output_2, ..., flags)

The return value is used for controlling the path through the code. It could be struct filled with data or error value.  

A function that fails may only effect a error variable. There should not be any other changes of the program state. 


##Layers
The main programming challenge in C is memory management. A good solution to manage memory is to structure the program in layers. It is not clear definition of what is a layer but a good staring point is to define is as functional system with a single purpose. 

layer_1{content}

layer_2{content ref_to_layer_1_content}


layer_3{content ref_to_layer_2_content}

Layer 1 is initialized first and denationalized last. Layer 2 is initialized second and denationalized second last, and so on. 

test_layer_1_init(l1_context);

test_layer_2_init(l2_context);

test_layer_3_init(l3_context);

Application using layer 3 in most cases. This is dependent on overall program structure.  

test_layer_3_init(l3_context);

test_layer_2_init(l2_context);

test_layer_1_init(l1_context);

Trying to combine 2 or more layers is troublesome in one layer is troublesome and it is better to create a layer that performs operations on multiple layers without necessary controlling the logic of the layers. 

One way of combining two layers is to create a independent layer. It means a layer that do not own the underlying layers but performs operation on them. 

independent_layer_result = operation(independent_layer, l1_context, l2_context)

#See source code in example folder. 

#A word on optimization
Assume there are N sequential operations with execution time T. Then the time of execution is TN and optimizing I operations to a execution time of H yields an improvement of (TN-(T(N-1) + IH))/TN = 1+IH/TN. In other words; if 10 operations take 10 ms to execute, then optimizing a single operation to 1 ms will not make much of a difference unless all other processes also have a similar execution time.
