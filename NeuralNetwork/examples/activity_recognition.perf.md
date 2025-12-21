## Hotspots
  38.36%  activity_recogn  activity_recognition  [.] Layer<double>::backward
  20.01%  activity_recogn  activity_recognition  [.] Layer<double>::forward
  14.99%  activity_recogn  activity_recognition  [.] std::vector<double, std::allocator<double> >::operator[]
   5.61%  activity_recogn  activity_recognition  [.] std::vector<std::vector<double, std::allocator<double> >, std::allocator<std::vector<double, std::allo   1.45%  activity_recogn  activity_recognition  [.] std::_Vector_base<double, std::allocator<double> >::_Vector_impl_data::_M_copy_data
   1.44%  activity_recogn  activity_recognition  [.] std::vector<double, std::allocator<double> >::operator[]
   0.84%  activity_recogn  activity_recognition  [.] std::max<double>
   0.79%  activity_recogn  activity_recognition  [.] __gnu_cxx::operator!=<double*, std::vector<double, std::allocator<double> > >
   0.68%  activity_recogn  activity_recognition  [.] ReLU<double>::derivative
   0.60%  activity_recogn  activity_recognition  [.] __gnu_cxx::__normal_iterator<double const*, std::vector<double, std::allocator<double> > >::__normal_i   0.58%  activity_recogn  activity_recognition  [.] __gnu_cxx::__normal_iterator<double*, std::vector<double, std::allocator<double> > >::base
   0.54%  activity_recogn  activity_recognition  [.] std::_Vector_base<double, std::allocator<double> >::_Vector_impl_data::_Vector_impl_data
   0.53%  activity_recogn  activity_recognition  [.] std::vector<double, std::allocator<double> >::size
   0.49%  activity_recogn  activity_recognition  [.] __gnu_cxx::__normal_iterator<double*, std::vector<double, std::allocator<double> > >::operator++      
   0.49%  activity_recogn  activity_recognition  [.] std::_Vector_base<double, std::allocator<double> >::~_Vector_base
   0.49%  activity_recogn  activity_recognition  [.] __gnu_cxx::__normal_iterator<double*, std::vector<double, std::allocator<double> > >::operator*       
   0.47%  activity_recogn  activity_recognition  [.] std::__fill_a1<double*, double>
   0.44%  activity_recogn  activity_recognition  [.] std::allocator<double>::~allocator
   0.39%  activity_recogn  activity_recognition  [.] std::_Vector_base<double, std::allocator<double> >::_M_create_storage
   0.37%  activity_recogn  activity_recognition  [.] __gnu_cxx::__normal_iterator<double*, std::vector<double, std::allocator<double> > >::__normal_iterato   0.36%  activity_recogn  activity_recognition  [.] std::vector<double, std::allocator<double> >::~vector
   0.36%  activity_recogn  activity_recognition  [.] std::allocator<double>::allocator
   0.32%  activity_recogn  activity_recognition  [.] ReLU<double>::activate

# Hotspot 1
  0.01 │     → call    std::vector<double, std::allocator<double> >::operator[]                         
  1.59 │       movsd   (%rax),%xmm0                                                                     
  8.87 │       mulsd   -0x78(%rbp),%xmm0                                                                
 11.68 │       movsd   %xmm0,-0x78(%rbp) 

  0.10 │       movsd   (%rax),%xmm0                                                                     
  0.34 │       addsd   -0x78(%rbp),%xmm0                                                                
 17.13 │       movsd   %xmm0,(%rax)                                                                     
       │52   for (int i = 0; i < outputSize; ++i) {                                                     
  2.21 │       addl    $0x1,-0x44(%rbp)    
       │     → call    std::vector<double, std::allocator<double> >::operator[]                         
0.07   │       movsd   (%rax),%xmm0                                                                       
0.63   │       movapd  %xmm0,%xmm3                                                                        
0.75   │       mulsd   -0x78(%rbp),%xmm3                                                                 
10.64  │       movsd   %xmm3,-0x78(%rbp)  
0.01   │     → call    std::vector<double, std::allocator<double> >::operator[]                           
0.01   │       movsd   (%rax),%xmm0                                                                     
9.23   │       subsd   -0x78(%rbp),%xmm0                                                                  
8.76   │       movsd   %xmm0,(%rax)                                                                     
       │59   for (int j = 0; j < inputSize; ++j) {                                                        
2.47   │       addl    $0x1,-0x3c(%rbp) 
# Hotspot 2
  2.91 │     → call    std::vector<double, std::allocator<double> >::operator[]
  0.01 │       movsd   (%rax),%xmm0
  6.92 │       mulsd   -0x80(%rbp),%xmm0
 29.97 │       movsd   %xmm0,-0x80(%rbp)
  0.01 │       mov     -0x58(%rbp),%eax
       │       movslq  %eax,%rdx
       │       lea     -0x50(%rbp),%rax                                                                                                                           │       mov     %rdx,%rsi                                                                                                                           
       │       mov     %rax,%rdi                                                                                                                           
       │     → call    std::vector<double, std::allocator<double> >::operator[]                                                                            
       │       movsd   (%rax),%xmm0                                                                                                                        
  0.47 │       addsd   -0x80(%rbp),%xmm0
 33.23 │       movsd   %xmm0,    (%rax)                                                                                                                        
       │32   for (int j = 0; j < inputSize; ++j) {
  4.18 │       addl    $0x1,-0x54(%rbp)
# Hotspot 3
 18.89 │      endbr64
  0.23 │      push    %rbp
  0.24 │      mov     %rsp,%rbp
 16.27 │      mov     %rdi,-0x8(%rbp)
  5.56 │      mov     %rsi,-0x10(%rbp)                                                                                                                            │1046 {                                                                                                                                             
       │1047 __glibcxx_requires_subscript(__n);                                                                                                            
       │1048 return *(this->_M_impl._M_start + __n);
  6.52 │      mov     -0x8(%rbp),%rax
  2.71 │      mov     (%rax),%rdx
 29.34 │      mov     -0x10(%rbp),%rax
  0.84 │      shl     $0x3,%rax                                                                                                                            
  0.27 │      add     %rdx,%rax                                                                                                                            
       │1047 }
  3.51 │      pop     %rbp
 15.60 │    ← ret     