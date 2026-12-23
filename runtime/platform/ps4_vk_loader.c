// Written by tools/gen_ps4_vk_loader.py; do not edit.
// The Vulkan functions the runtime calls, forwarded to the driver linked into the game. One instance.
#include <vulkan/vulkan.h>

PFN_vkVoidFunction vk_icdGetInstanceProcAddr(VkInstance instance, const char *name);   // the driver
static VkInstance instance;

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetInstanceProcAddr(VkInstance i, const char *name) {
    return vk_icdGetInstanceProcAddr(i, name);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateInstance(const VkInstanceCreateInfo *info, const VkAllocationCallbacks *alloc,
                                                VkInstance *out) {
    PFN_vkCreateInstance f = (PFN_vkCreateInstance)vk_icdGetInstanceProcAddr(NULL, "vkCreateInstance");
    VkResult r = f(info, alloc, out);
    if (r == VK_SUCCESS) instance = *out;
    return r;
}

VKAPI_ATTR VkResult VKAPI_CALL vkAcquireNextImageKHR(VkDevice device, VkSwapchainKHR swapchain, uint64_t timeout, VkSemaphore semaphore, VkFence fence, uint32_t* pImageIndex) {
    static PFN_vkAcquireNextImageKHR f;
    if (!f) f = (PFN_vkAcquireNextImageKHR)vk_icdGetInstanceProcAddr(instance, "vkAcquireNextImageKHR");
    return f(device, swapchain, timeout, semaphore, fence, pImageIndex);
}

VKAPI_ATTR VkResult VKAPI_CALL vkAllocateCommandBuffers(VkDevice device, const VkCommandBufferAllocateInfo* pAllocateInfo, VkCommandBuffer* pCommandBuffers) {
    static PFN_vkAllocateCommandBuffers f;
    if (!f) f = (PFN_vkAllocateCommandBuffers)vk_icdGetInstanceProcAddr(instance, "vkAllocateCommandBuffers");
    return f(device, pAllocateInfo, pCommandBuffers);
}

VKAPI_ATTR VkResult VKAPI_CALL vkAllocateDescriptorSets(VkDevice device, const VkDescriptorSetAllocateInfo* pAllocateInfo, VkDescriptorSet* pDescriptorSets) {
    static PFN_vkAllocateDescriptorSets f;
    if (!f) f = (PFN_vkAllocateDescriptorSets)vk_icdGetInstanceProcAddr(instance, "vkAllocateDescriptorSets");
    return f(device, pAllocateInfo, pDescriptorSets);
}

VKAPI_ATTR VkResult VKAPI_CALL vkAllocateMemory(VkDevice device, const VkMemoryAllocateInfo* pAllocateInfo, const VkAllocationCallbacks* pAllocator, VkDeviceMemory* pMemory) {
    static PFN_vkAllocateMemory f;
    if (!f) f = (PFN_vkAllocateMemory)vk_icdGetInstanceProcAddr(instance, "vkAllocateMemory");
    return f(device, pAllocateInfo, pAllocator, pMemory);
}

VKAPI_ATTR VkResult VKAPI_CALL vkBeginCommandBuffer(VkCommandBuffer commandBuffer, const VkCommandBufferBeginInfo* pBeginInfo) {
    static PFN_vkBeginCommandBuffer f;
    if (!f) f = (PFN_vkBeginCommandBuffer)vk_icdGetInstanceProcAddr(instance, "vkBeginCommandBuffer");
    return f(commandBuffer, pBeginInfo);
}

VKAPI_ATTR VkResult VKAPI_CALL vkBindBufferMemory(VkDevice device, VkBuffer buffer, VkDeviceMemory memory, VkDeviceSize memoryOffset) {
    static PFN_vkBindBufferMemory f;
    if (!f) f = (PFN_vkBindBufferMemory)vk_icdGetInstanceProcAddr(instance, "vkBindBufferMemory");
    return f(device, buffer, memory, memoryOffset);
}

VKAPI_ATTR VkResult VKAPI_CALL vkBindBufferMemory2(VkDevice device, uint32_t bindInfoCount, const VkBindBufferMemoryInfo* pBindInfos) {
    static PFN_vkBindBufferMemory2 f;
    if (!f) f = (PFN_vkBindBufferMemory2)vk_icdGetInstanceProcAddr(instance, "vkBindBufferMemory2");
    return f(device, bindInfoCount, pBindInfos);
}

VKAPI_ATTR VkResult VKAPI_CALL vkBindBufferMemory2KHR(VkDevice device, uint32_t bindInfoCount, const VkBindBufferMemoryInfo* pBindInfos) {
    static PFN_vkBindBufferMemory2KHR f;
    if (!f) f = (PFN_vkBindBufferMemory2KHR)vk_icdGetInstanceProcAddr(instance, "vkBindBufferMemory2KHR");
    return f(device, bindInfoCount, pBindInfos);
}

VKAPI_ATTR VkResult VKAPI_CALL vkBindImageMemory(VkDevice device, VkImage image, VkDeviceMemory memory, VkDeviceSize memoryOffset) {
    static PFN_vkBindImageMemory f;
    if (!f) f = (PFN_vkBindImageMemory)vk_icdGetInstanceProcAddr(instance, "vkBindImageMemory");
    return f(device, image, memory, memoryOffset);
}

VKAPI_ATTR VkResult VKAPI_CALL vkBindImageMemory2(VkDevice device, uint32_t bindInfoCount, const VkBindImageMemoryInfo* pBindInfos) {
    static PFN_vkBindImageMemory2 f;
    if (!f) f = (PFN_vkBindImageMemory2)vk_icdGetInstanceProcAddr(instance, "vkBindImageMemory2");
    return f(device, bindInfoCount, pBindInfos);
}

VKAPI_ATTR VkResult VKAPI_CALL vkBindImageMemory2KHR(VkDevice device, uint32_t bindInfoCount, const VkBindImageMemoryInfo* pBindInfos) {
    static PFN_vkBindImageMemory2KHR f;
    if (!f) f = (PFN_vkBindImageMemory2KHR)vk_icdGetInstanceProcAddr(instance, "vkBindImageMemory2KHR");
    return f(device, bindInfoCount, pBindInfos);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBeginQuery(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query, VkQueryControlFlags flags) {
    static PFN_vkCmdBeginQuery f;
    if (!f) f = (PFN_vkCmdBeginQuery)vk_icdGetInstanceProcAddr(instance, "vkCmdBeginQuery");
    f(commandBuffer, queryPool, query, flags);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBeginRendering(VkCommandBuffer commandBuffer, const VkRenderingInfo* pRenderingInfo) {
    static PFN_vkCmdBeginRendering f;
    if (!f) f = (PFN_vkCmdBeginRendering)vk_icdGetInstanceProcAddr(instance, "vkCmdBeginRendering");
    f(commandBuffer, pRenderingInfo);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBeginRenderingKHR(VkCommandBuffer commandBuffer, const VkRenderingInfo* pRenderingInfo) {
    static PFN_vkCmdBeginRenderingKHR f;
    if (!f) f = (PFN_vkCmdBeginRenderingKHR)vk_icdGetInstanceProcAddr(instance, "vkCmdBeginRenderingKHR");
    f(commandBuffer, pRenderingInfo);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBindDescriptorSets(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t firstSet, uint32_t descriptorSetCount, const VkDescriptorSet* pDescriptorSets, uint32_t dynamicOffsetCount, const uint32_t* pDynamicOffsets) {
    static PFN_vkCmdBindDescriptorSets f;
    if (!f) f = (PFN_vkCmdBindDescriptorSets)vk_icdGetInstanceProcAddr(instance, "vkCmdBindDescriptorSets");
    f(commandBuffer, pipelineBindPoint, layout, firstSet, descriptorSetCount, pDescriptorSets, dynamicOffsetCount, pDynamicOffsets);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBindIndexBuffer(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkIndexType indexType) {
    static PFN_vkCmdBindIndexBuffer f;
    if (!f) f = (PFN_vkCmdBindIndexBuffer)vk_icdGetInstanceProcAddr(instance, "vkCmdBindIndexBuffer");
    f(commandBuffer, buffer, offset, indexType);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBindPipeline(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline) {
    static PFN_vkCmdBindPipeline f;
    if (!f) f = (PFN_vkCmdBindPipeline)vk_icdGetInstanceProcAddr(instance, "vkCmdBindPipeline");
    f(commandBuffer, pipelineBindPoint, pipeline);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBindVertexBuffers(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets) {
    static PFN_vkCmdBindVertexBuffers f;
    if (!f) f = (PFN_vkCmdBindVertexBuffers)vk_icdGetInstanceProcAddr(instance, "vkCmdBindVertexBuffers");
    f(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBindVertexBuffers2(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets, const VkDeviceSize* pSizes, const VkDeviceSize* pStrides) {
    static PFN_vkCmdBindVertexBuffers2 f;
    if (!f) f = (PFN_vkCmdBindVertexBuffers2)vk_icdGetInstanceProcAddr(instance, "vkCmdBindVertexBuffers2");
    f(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets, pSizes, pStrides);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBlitImage(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkImageBlit* pRegions, VkFilter filter) {
    static PFN_vkCmdBlitImage f;
    if (!f) f = (PFN_vkCmdBlitImage)vk_icdGetInstanceProcAddr(instance, "vkCmdBlitImage");
    f(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions, filter);
}

VKAPI_ATTR void VKAPI_CALL vkCmdClearAttachments(VkCommandBuffer commandBuffer, uint32_t attachmentCount, const VkClearAttachment* pAttachments, uint32_t rectCount, const VkClearRect* pRects) {
    static PFN_vkCmdClearAttachments f;
    if (!f) f = (PFN_vkCmdClearAttachments)vk_icdGetInstanceProcAddr(instance, "vkCmdClearAttachments");
    f(commandBuffer, attachmentCount, pAttachments, rectCount, pRects);
}

VKAPI_ATTR void VKAPI_CALL vkCmdClearColorImage(VkCommandBuffer commandBuffer, VkImage image, VkImageLayout imageLayout, const VkClearColorValue* pColor, uint32_t rangeCount, const VkImageSubresourceRange* pRanges) {
    static PFN_vkCmdClearColorImage f;
    if (!f) f = (PFN_vkCmdClearColorImage)vk_icdGetInstanceProcAddr(instance, "vkCmdClearColorImage");
    f(commandBuffer, image, imageLayout, pColor, rangeCount, pRanges);
}

VKAPI_ATTR void VKAPI_CALL vkCmdClearDepthStencilImage(VkCommandBuffer commandBuffer, VkImage image, VkImageLayout imageLayout, const VkClearDepthStencilValue* pDepthStencil, uint32_t rangeCount, const VkImageSubresourceRange* pRanges) {
    static PFN_vkCmdClearDepthStencilImage f;
    if (!f) f = (PFN_vkCmdClearDepthStencilImage)vk_icdGetInstanceProcAddr(instance, "vkCmdClearDepthStencilImage");
    f(commandBuffer, image, imageLayout, pDepthStencil, rangeCount, pRanges);
}

VKAPI_ATTR void VKAPI_CALL vkCmdCopyBuffer(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferCopy* pRegions) {
    static PFN_vkCmdCopyBuffer f;
    if (!f) f = (PFN_vkCmdCopyBuffer)vk_icdGetInstanceProcAddr(instance, "vkCmdCopyBuffer");
    f(commandBuffer, srcBuffer, dstBuffer, regionCount, pRegions);
}

VKAPI_ATTR void VKAPI_CALL vkCmdCopyBufferToImage(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkBufferImageCopy* pRegions) {
    static PFN_vkCmdCopyBufferToImage f;
    if (!f) f = (PFN_vkCmdCopyBufferToImage)vk_icdGetInstanceProcAddr(instance, "vkCmdCopyBufferToImage");
    f(commandBuffer, srcBuffer, dstImage, dstImageLayout, regionCount, pRegions);
}

VKAPI_ATTR void VKAPI_CALL vkCmdCopyImage(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkImageCopy* pRegions) {
    static PFN_vkCmdCopyImage f;
    if (!f) f = (PFN_vkCmdCopyImage)vk_icdGetInstanceProcAddr(instance, "vkCmdCopyImage");
    f(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions);
}

VKAPI_ATTR void VKAPI_CALL vkCmdCopyImageToBuffer(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferImageCopy* pRegions) {
    static PFN_vkCmdCopyImageToBuffer f;
    if (!f) f = (PFN_vkCmdCopyImageToBuffer)vk_icdGetInstanceProcAddr(instance, "vkCmdCopyImageToBuffer");
    f(commandBuffer, srcImage, srcImageLayout, dstBuffer, regionCount, pRegions);
}

VKAPI_ATTR void VKAPI_CALL vkCmdDispatch(VkCommandBuffer commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ) {
    static PFN_vkCmdDispatch f;
    if (!f) f = (PFN_vkCmdDispatch)vk_icdGetInstanceProcAddr(instance, "vkCmdDispatch");
    f(commandBuffer, groupCountX, groupCountY, groupCountZ);
}

VKAPI_ATTR void VKAPI_CALL vkCmdDispatchIndirect(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset) {
    static PFN_vkCmdDispatchIndirect f;
    if (!f) f = (PFN_vkCmdDispatchIndirect)vk_icdGetInstanceProcAddr(instance, "vkCmdDispatchIndirect");
    f(commandBuffer, buffer, offset);
}

VKAPI_ATTR void VKAPI_CALL vkCmdDraw(VkCommandBuffer commandBuffer, uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance) {
    static PFN_vkCmdDraw f;
    if (!f) f = (PFN_vkCmdDraw)vk_icdGetInstanceProcAddr(instance, "vkCmdDraw");
    f(commandBuffer, vertexCount, instanceCount, firstVertex, firstInstance);
}

VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndexed(VkCommandBuffer commandBuffer, uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t vertexOffset, uint32_t firstInstance) {
    static PFN_vkCmdDrawIndexed f;
    if (!f) f = (PFN_vkCmdDrawIndexed)vk_icdGetInstanceProcAddr(instance, "vkCmdDrawIndexed");
    f(commandBuffer, indexCount, instanceCount, firstIndex, vertexOffset, firstInstance);
}

VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndexedIndirect(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, uint32_t drawCount, uint32_t stride) {
    static PFN_vkCmdDrawIndexedIndirect f;
    if (!f) f = (PFN_vkCmdDrawIndexedIndirect)vk_icdGetInstanceProcAddr(instance, "vkCmdDrawIndexedIndirect");
    f(commandBuffer, buffer, offset, drawCount, stride);
}

VKAPI_ATTR void VKAPI_CALL vkCmdEndQuery(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query) {
    static PFN_vkCmdEndQuery f;
    if (!f) f = (PFN_vkCmdEndQuery)vk_icdGetInstanceProcAddr(instance, "vkCmdEndQuery");
    f(commandBuffer, queryPool, query);
}

VKAPI_ATTR void VKAPI_CALL vkCmdEndRendering(VkCommandBuffer commandBuffer) {
    static PFN_vkCmdEndRendering f;
    if (!f) f = (PFN_vkCmdEndRendering)vk_icdGetInstanceProcAddr(instance, "vkCmdEndRendering");
    f(commandBuffer);
}

VKAPI_ATTR void VKAPI_CALL vkCmdEndRenderingKHR(VkCommandBuffer commandBuffer) {
    static PFN_vkCmdEndRenderingKHR f;
    if (!f) f = (PFN_vkCmdEndRenderingKHR)vk_icdGetInstanceProcAddr(instance, "vkCmdEndRenderingKHR");
    f(commandBuffer);
}

VKAPI_ATTR void VKAPI_CALL vkCmdExecuteCommands(VkCommandBuffer commandBuffer, uint32_t commandBufferCount, const VkCommandBuffer* pCommandBuffers) {
    static PFN_vkCmdExecuteCommands f;
    if (!f) f = (PFN_vkCmdExecuteCommands)vk_icdGetInstanceProcAddr(instance, "vkCmdExecuteCommands");
    f(commandBuffer, commandBufferCount, pCommandBuffers);
}

VKAPI_ATTR void VKAPI_CALL vkCmdFillBuffer(VkCommandBuffer commandBuffer, VkBuffer dstBuffer, VkDeviceSize dstOffset, VkDeviceSize size, uint32_t data) {
    static PFN_vkCmdFillBuffer f;
    if (!f) f = (PFN_vkCmdFillBuffer)vk_icdGetInstanceProcAddr(instance, "vkCmdFillBuffer");
    f(commandBuffer, dstBuffer, dstOffset, size, data);
}

VKAPI_ATTR void VKAPI_CALL vkCmdPipelineBarrier(VkCommandBuffer commandBuffer, VkPipelineStageFlags srcStageMask, VkPipelineStageFlags dstStageMask, VkDependencyFlags dependencyFlags, uint32_t memoryBarrierCount, const VkMemoryBarrier* pMemoryBarriers, uint32_t bufferMemoryBarrierCount, const VkBufferMemoryBarrier* pBufferMemoryBarriers, uint32_t imageMemoryBarrierCount, const VkImageMemoryBarrier* pImageMemoryBarriers) {
    static PFN_vkCmdPipelineBarrier f;
    if (!f) f = (PFN_vkCmdPipelineBarrier)vk_icdGetInstanceProcAddr(instance, "vkCmdPipelineBarrier");
    f(commandBuffer, srcStageMask, dstStageMask, dependencyFlags, memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount, pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers);
}

VKAPI_ATTR void VKAPI_CALL vkCmdPipelineBarrier2(VkCommandBuffer commandBuffer, const VkDependencyInfo* pDependencyInfo) {
    static PFN_vkCmdPipelineBarrier2 f;
    if (!f) f = (PFN_vkCmdPipelineBarrier2)vk_icdGetInstanceProcAddr(instance, "vkCmdPipelineBarrier2");
    f(commandBuffer, pDependencyInfo);
}

VKAPI_ATTR void VKAPI_CALL vkCmdPushConstants(VkCommandBuffer commandBuffer, VkPipelineLayout layout, VkShaderStageFlags stageFlags, uint32_t offset, uint32_t size, const void* pValues) {
    static PFN_vkCmdPushConstants f;
    if (!f) f = (PFN_vkCmdPushConstants)vk_icdGetInstanceProcAddr(instance, "vkCmdPushConstants");
    f(commandBuffer, layout, stageFlags, offset, size, pValues);
}

VKAPI_ATTR void VKAPI_CALL vkCmdPushDescriptorSetKHR(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t set, uint32_t descriptorWriteCount, const VkWriteDescriptorSet* pDescriptorWrites) {
    static PFN_vkCmdPushDescriptorSetKHR f;
    if (!f) f = (PFN_vkCmdPushDescriptorSetKHR)vk_icdGetInstanceProcAddr(instance, "vkCmdPushDescriptorSetKHR");
    f(commandBuffer, pipelineBindPoint, layout, set, descriptorWriteCount, pDescriptorWrites);
}

VKAPI_ATTR void VKAPI_CALL vkCmdPushDescriptorSetWithTemplateKHR(VkCommandBuffer commandBuffer, VkDescriptorUpdateTemplate descriptorUpdateTemplate, VkPipelineLayout layout, uint32_t set, const void* pData) {
    static PFN_vkCmdPushDescriptorSetWithTemplateKHR f;
    if (!f) f = (PFN_vkCmdPushDescriptorSetWithTemplateKHR)vk_icdGetInstanceProcAddr(instance, "vkCmdPushDescriptorSetWithTemplateKHR");
    f(commandBuffer, descriptorUpdateTemplate, layout, set, pData);
}

VKAPI_ATTR void VKAPI_CALL vkCmdResetQueryPool(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount) {
    static PFN_vkCmdResetQueryPool f;
    if (!f) f = (PFN_vkCmdResetQueryPool)vk_icdGetInstanceProcAddr(instance, "vkCmdResetQueryPool");
    f(commandBuffer, queryPool, firstQuery, queryCount);
}

VKAPI_ATTR void VKAPI_CALL vkCmdResolveImage(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkImageResolve* pRegions) {
    static PFN_vkCmdResolveImage f;
    if (!f) f = (PFN_vkCmdResolveImage)vk_icdGetInstanceProcAddr(instance, "vkCmdResolveImage");
    f(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetAlphaToCoverageEnableEXT(VkCommandBuffer commandBuffer, VkBool32 alphaToCoverageEnable) {
    static PFN_vkCmdSetAlphaToCoverageEnableEXT f;
    if (!f) f = (PFN_vkCmdSetAlphaToCoverageEnableEXT)vk_icdGetInstanceProcAddr(instance, "vkCmdSetAlphaToCoverageEnableEXT");
    f(commandBuffer, alphaToCoverageEnable);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetBlendConstants(VkCommandBuffer commandBuffer, const float blendConstants[4]) {
    static PFN_vkCmdSetBlendConstants f;
    if (!f) f = (PFN_vkCmdSetBlendConstants)vk_icdGetInstanceProcAddr(instance, "vkCmdSetBlendConstants");
    f(commandBuffer, blendConstants);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetColorBlendEnableEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkBool32* pColorBlendEnables) {
    static PFN_vkCmdSetColorBlendEnableEXT f;
    if (!f) f = (PFN_vkCmdSetColorBlendEnableEXT)vk_icdGetInstanceProcAddr(instance, "vkCmdSetColorBlendEnableEXT");
    f(commandBuffer, firstAttachment, attachmentCount, pColorBlendEnables);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetColorBlendEquationEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkColorBlendEquationEXT* pColorBlendEquations) {
    static PFN_vkCmdSetColorBlendEquationEXT f;
    if (!f) f = (PFN_vkCmdSetColorBlendEquationEXT)vk_icdGetInstanceProcAddr(instance, "vkCmdSetColorBlendEquationEXT");
    f(commandBuffer, firstAttachment, attachmentCount, pColorBlendEquations);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetColorWriteMaskEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkColorComponentFlags* pColorWriteMasks) {
    static PFN_vkCmdSetColorWriteMaskEXT f;
    if (!f) f = (PFN_vkCmdSetColorWriteMaskEXT)vk_icdGetInstanceProcAddr(instance, "vkCmdSetColorWriteMaskEXT");
    f(commandBuffer, firstAttachment, attachmentCount, pColorWriteMasks);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetCullMode(VkCommandBuffer commandBuffer, VkCullModeFlags cullMode) {
    static PFN_vkCmdSetCullMode f;
    if (!f) f = (PFN_vkCmdSetCullMode)vk_icdGetInstanceProcAddr(instance, "vkCmdSetCullMode");
    f(commandBuffer, cullMode);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthBias(VkCommandBuffer commandBuffer, float depthBiasConstantFactor, float depthBiasClamp, float depthBiasSlopeFactor) {
    static PFN_vkCmdSetDepthBias f;
    if (!f) f = (PFN_vkCmdSetDepthBias)vk_icdGetInstanceProcAddr(instance, "vkCmdSetDepthBias");
    f(commandBuffer, depthBiasConstantFactor, depthBiasClamp, depthBiasSlopeFactor);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthBiasEnable(VkCommandBuffer commandBuffer, VkBool32 depthBiasEnable) {
    static PFN_vkCmdSetDepthBiasEnable f;
    if (!f) f = (PFN_vkCmdSetDepthBiasEnable)vk_icdGetInstanceProcAddr(instance, "vkCmdSetDepthBiasEnable");
    f(commandBuffer, depthBiasEnable);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthClampEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthClampEnable) {
    static PFN_vkCmdSetDepthClampEnableEXT f;
    if (!f) f = (PFN_vkCmdSetDepthClampEnableEXT)vk_icdGetInstanceProcAddr(instance, "vkCmdSetDepthClampEnableEXT");
    f(commandBuffer, depthClampEnable);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthCompareOp(VkCommandBuffer commandBuffer, VkCompareOp depthCompareOp) {
    static PFN_vkCmdSetDepthCompareOp f;
    if (!f) f = (PFN_vkCmdSetDepthCompareOp)vk_icdGetInstanceProcAddr(instance, "vkCmdSetDepthCompareOp");
    f(commandBuffer, depthCompareOp);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthTestEnable(VkCommandBuffer commandBuffer, VkBool32 depthTestEnable) {
    static PFN_vkCmdSetDepthTestEnable f;
    if (!f) f = (PFN_vkCmdSetDepthTestEnable)vk_icdGetInstanceProcAddr(instance, "vkCmdSetDepthTestEnable");
    f(commandBuffer, depthTestEnable);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthWriteEnable(VkCommandBuffer commandBuffer, VkBool32 depthWriteEnable) {
    static PFN_vkCmdSetDepthWriteEnable f;
    if (!f) f = (PFN_vkCmdSetDepthWriteEnable)vk_icdGetInstanceProcAddr(instance, "vkCmdSetDepthWriteEnable");
    f(commandBuffer, depthWriteEnable);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetFrontFace(VkCommandBuffer commandBuffer, VkFrontFace frontFace) {
    static PFN_vkCmdSetFrontFace f;
    if (!f) f = (PFN_vkCmdSetFrontFace)vk_icdGetInstanceProcAddr(instance, "vkCmdSetFrontFace");
    f(commandBuffer, frontFace);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetPolygonModeEXT(VkCommandBuffer commandBuffer, VkPolygonMode polygonMode) {
    static PFN_vkCmdSetPolygonModeEXT f;
    if (!f) f = (PFN_vkCmdSetPolygonModeEXT)vk_icdGetInstanceProcAddr(instance, "vkCmdSetPolygonModeEXT");
    f(commandBuffer, polygonMode);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetPrimitiveRestartEnable(VkCommandBuffer commandBuffer, VkBool32 primitiveRestartEnable) {
    static PFN_vkCmdSetPrimitiveRestartEnable f;
    if (!f) f = (PFN_vkCmdSetPrimitiveRestartEnable)vk_icdGetInstanceProcAddr(instance, "vkCmdSetPrimitiveRestartEnable");
    f(commandBuffer, primitiveRestartEnable);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetPrimitiveTopology(VkCommandBuffer commandBuffer, VkPrimitiveTopology primitiveTopology) {
    static PFN_vkCmdSetPrimitiveTopology f;
    if (!f) f = (PFN_vkCmdSetPrimitiveTopology)vk_icdGetInstanceProcAddr(instance, "vkCmdSetPrimitiveTopology");
    f(commandBuffer, primitiveTopology);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetRasterizerDiscardEnable(VkCommandBuffer commandBuffer, VkBool32 rasterizerDiscardEnable) {
    static PFN_vkCmdSetRasterizerDiscardEnable f;
    if (!f) f = (PFN_vkCmdSetRasterizerDiscardEnable)vk_icdGetInstanceProcAddr(instance, "vkCmdSetRasterizerDiscardEnable");
    f(commandBuffer, rasterizerDiscardEnable);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetScissor(VkCommandBuffer commandBuffer, uint32_t firstScissor, uint32_t scissorCount, const VkRect2D* pScissors) {
    static PFN_vkCmdSetScissor f;
    if (!f) f = (PFN_vkCmdSetScissor)vk_icdGetInstanceProcAddr(instance, "vkCmdSetScissor");
    f(commandBuffer, firstScissor, scissorCount, pScissors);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetScissorWithCount(VkCommandBuffer commandBuffer, uint32_t scissorCount, const VkRect2D* pScissors) {
    static PFN_vkCmdSetScissorWithCount f;
    if (!f) f = (PFN_vkCmdSetScissorWithCount)vk_icdGetInstanceProcAddr(instance, "vkCmdSetScissorWithCount");
    f(commandBuffer, scissorCount, pScissors);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetStencilCompareMask(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, uint32_t compareMask) {
    static PFN_vkCmdSetStencilCompareMask f;
    if (!f) f = (PFN_vkCmdSetStencilCompareMask)vk_icdGetInstanceProcAddr(instance, "vkCmdSetStencilCompareMask");
    f(commandBuffer, faceMask, compareMask);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetStencilOp(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, VkStencilOp failOp, VkStencilOp passOp, VkStencilOp depthFailOp, VkCompareOp compareOp) {
    static PFN_vkCmdSetStencilOp f;
    if (!f) f = (PFN_vkCmdSetStencilOp)vk_icdGetInstanceProcAddr(instance, "vkCmdSetStencilOp");
    f(commandBuffer, faceMask, failOp, passOp, depthFailOp, compareOp);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetStencilReference(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, uint32_t reference) {
    static PFN_vkCmdSetStencilReference f;
    if (!f) f = (PFN_vkCmdSetStencilReference)vk_icdGetInstanceProcAddr(instance, "vkCmdSetStencilReference");
    f(commandBuffer, faceMask, reference);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetStencilTestEnable(VkCommandBuffer commandBuffer, VkBool32 stencilTestEnable) {
    static PFN_vkCmdSetStencilTestEnable f;
    if (!f) f = (PFN_vkCmdSetStencilTestEnable)vk_icdGetInstanceProcAddr(instance, "vkCmdSetStencilTestEnable");
    f(commandBuffer, stencilTestEnable);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetStencilWriteMask(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, uint32_t writeMask) {
    static PFN_vkCmdSetStencilWriteMask f;
    if (!f) f = (PFN_vkCmdSetStencilWriteMask)vk_icdGetInstanceProcAddr(instance, "vkCmdSetStencilWriteMask");
    f(commandBuffer, faceMask, writeMask);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetVertexInputEXT(VkCommandBuffer commandBuffer, uint32_t vertexBindingDescriptionCount, const VkVertexInputBindingDescription2EXT* pVertexBindingDescriptions, uint32_t vertexAttributeDescriptionCount, const VkVertexInputAttributeDescription2EXT* pVertexAttributeDescriptions) {
    static PFN_vkCmdSetVertexInputEXT f;
    if (!f) f = (PFN_vkCmdSetVertexInputEXT)vk_icdGetInstanceProcAddr(instance, "vkCmdSetVertexInputEXT");
    f(commandBuffer, vertexBindingDescriptionCount, pVertexBindingDescriptions, vertexAttributeDescriptionCount, pVertexAttributeDescriptions);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetViewport(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkViewport* pViewports) {
    static PFN_vkCmdSetViewport f;
    if (!f) f = (PFN_vkCmdSetViewport)vk_icdGetInstanceProcAddr(instance, "vkCmdSetViewport");
    f(commandBuffer, firstViewport, viewportCount, pViewports);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetViewportWithCount(VkCommandBuffer commandBuffer, uint32_t viewportCount, const VkViewport* pViewports) {
    static PFN_vkCmdSetViewportWithCount f;
    if (!f) f = (PFN_vkCmdSetViewportWithCount)vk_icdGetInstanceProcAddr(instance, "vkCmdSetViewportWithCount");
    f(commandBuffer, viewportCount, pViewports);
}

VKAPI_ATTR void VKAPI_CALL vkCmdWriteBufferMarkerAMD(VkCommandBuffer commandBuffer, VkPipelineStageFlagBits pipelineStage, VkBuffer dstBuffer, VkDeviceSize dstOffset, uint32_t marker) {
    static PFN_vkCmdWriteBufferMarkerAMD f;
    if (!f) f = (PFN_vkCmdWriteBufferMarkerAMD)vk_icdGetInstanceProcAddr(instance, "vkCmdWriteBufferMarkerAMD");
    f(commandBuffer, pipelineStage, dstBuffer, dstOffset, marker);
}

VKAPI_ATTR void VKAPI_CALL vkCmdWriteTimestamp(VkCommandBuffer commandBuffer, VkPipelineStageFlagBits pipelineStage, VkQueryPool queryPool, uint32_t query) {
    static PFN_vkCmdWriteTimestamp f;
    if (!f) f = (PFN_vkCmdWriteTimestamp)vk_icdGetInstanceProcAddr(instance, "vkCmdWriteTimestamp");
    f(commandBuffer, pipelineStage, queryPool, query);
}

VKAPI_ATTR void VKAPI_CALL vkCmdWriteTimestamp2(VkCommandBuffer commandBuffer, VkPipelineStageFlags2 stage, VkQueryPool queryPool, uint32_t query) {
    static PFN_vkCmdWriteTimestamp2 f;
    if (!f) f = (PFN_vkCmdWriteTimestamp2)vk_icdGetInstanceProcAddr(instance, "vkCmdWriteTimestamp2");
    f(commandBuffer, stage, queryPool, query);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateBuffer(VkDevice device, const VkBufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBuffer* pBuffer) {
    static PFN_vkCreateBuffer f;
    if (!f) f = (PFN_vkCreateBuffer)vk_icdGetInstanceProcAddr(instance, "vkCreateBuffer");
    return f(device, pCreateInfo, pAllocator, pBuffer);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateBufferView(VkDevice device, const VkBufferViewCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBufferView* pView) {
    static PFN_vkCreateBufferView f;
    if (!f) f = (PFN_vkCreateBufferView)vk_icdGetInstanceProcAddr(instance, "vkCreateBufferView");
    return f(device, pCreateInfo, pAllocator, pView);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateCommandPool(VkDevice device, const VkCommandPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCommandPool* pCommandPool) {
    static PFN_vkCreateCommandPool f;
    if (!f) f = (PFN_vkCreateCommandPool)vk_icdGetInstanceProcAddr(instance, "vkCreateCommandPool");
    return f(device, pCreateInfo, pAllocator, pCommandPool);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateComputePipelines(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkComputePipelineCreateInfo* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines) {
    static PFN_vkCreateComputePipelines f;
    if (!f) f = (PFN_vkCreateComputePipelines)vk_icdGetInstanceProcAddr(instance, "vkCreateComputePipelines");
    return f(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateDebugUtilsMessengerEXT(VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDebugUtilsMessengerEXT* pMessenger) {
    static PFN_vkCreateDebugUtilsMessengerEXT f;
    if (!f) f = (PFN_vkCreateDebugUtilsMessengerEXT)vk_icdGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT");
    return f(instance, pCreateInfo, pAllocator, pMessenger);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorPool(VkDevice device, const VkDescriptorPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorPool* pDescriptorPool) {
    static PFN_vkCreateDescriptorPool f;
    if (!f) f = (PFN_vkCreateDescriptorPool)vk_icdGetInstanceProcAddr(instance, "vkCreateDescriptorPool");
    return f(device, pCreateInfo, pAllocator, pDescriptorPool);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorSetLayout(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorSetLayout* pSetLayout) {
    static PFN_vkCreateDescriptorSetLayout f;
    if (!f) f = (PFN_vkCreateDescriptorSetLayout)vk_icdGetInstanceProcAddr(instance, "vkCreateDescriptorSetLayout");
    return f(device, pCreateInfo, pAllocator, pSetLayout);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorUpdateTemplate(VkDevice device, const VkDescriptorUpdateTemplateCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorUpdateTemplate* pDescriptorUpdateTemplate) {
    static PFN_vkCreateDescriptorUpdateTemplate f;
    if (!f) f = (PFN_vkCreateDescriptorUpdateTemplate)vk_icdGetInstanceProcAddr(instance, "vkCreateDescriptorUpdateTemplate");
    return f(device, pCreateInfo, pAllocator, pDescriptorUpdateTemplate);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateDevice(VkPhysicalDevice physicalDevice, const VkDeviceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDevice* pDevice) {
    static PFN_vkCreateDevice f;
    if (!f) f = (PFN_vkCreateDevice)vk_icdGetInstanceProcAddr(instance, "vkCreateDevice");
    return f(physicalDevice, pCreateInfo, pAllocator, pDevice);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateFence(VkDevice device, const VkFenceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkFence* pFence) {
    static PFN_vkCreateFence f;
    if (!f) f = (PFN_vkCreateFence)vk_icdGetInstanceProcAddr(instance, "vkCreateFence");
    return f(device, pCreateInfo, pAllocator, pFence);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateFramebuffer(VkDevice device, const VkFramebufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkFramebuffer* pFramebuffer) {
    static PFN_vkCreateFramebuffer f;
    if (!f) f = (PFN_vkCreateFramebuffer)vk_icdGetInstanceProcAddr(instance, "vkCreateFramebuffer");
    return f(device, pCreateInfo, pAllocator, pFramebuffer);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateGraphicsPipelines(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkGraphicsPipelineCreateInfo* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines) {
    static PFN_vkCreateGraphicsPipelines f;
    if (!f) f = (PFN_vkCreateGraphicsPipelines)vk_icdGetInstanceProcAddr(instance, "vkCreateGraphicsPipelines");
    return f(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateImage(VkDevice device, const VkImageCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkImage* pImage) {
    static PFN_vkCreateImage f;
    if (!f) f = (PFN_vkCreateImage)vk_icdGetInstanceProcAddr(instance, "vkCreateImage");
    return f(device, pCreateInfo, pAllocator, pImage);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateImageView(VkDevice device, const VkImageViewCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkImageView* pView) {
    static PFN_vkCreateImageView f;
    if (!f) f = (PFN_vkCreateImageView)vk_icdGetInstanceProcAddr(instance, "vkCreateImageView");
    return f(device, pCreateInfo, pAllocator, pView);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreatePipelineCache(VkDevice device, const VkPipelineCacheCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineCache* pPipelineCache) {
    static PFN_vkCreatePipelineCache f;
    if (!f) f = (PFN_vkCreatePipelineCache)vk_icdGetInstanceProcAddr(instance, "vkCreatePipelineCache");
    return f(device, pCreateInfo, pAllocator, pPipelineCache);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreatePipelineLayout(VkDevice device, const VkPipelineLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineLayout* pPipelineLayout) {
    static PFN_vkCreatePipelineLayout f;
    if (!f) f = (PFN_vkCreatePipelineLayout)vk_icdGetInstanceProcAddr(instance, "vkCreatePipelineLayout");
    return f(device, pCreateInfo, pAllocator, pPipelineLayout);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateQueryPool(VkDevice device, const VkQueryPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkQueryPool* pQueryPool) {
    static PFN_vkCreateQueryPool f;
    if (!f) f = (PFN_vkCreateQueryPool)vk_icdGetInstanceProcAddr(instance, "vkCreateQueryPool");
    return f(device, pCreateInfo, pAllocator, pQueryPool);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateRenderPass(VkDevice device, const VkRenderPassCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkRenderPass* pRenderPass) {
    static PFN_vkCreateRenderPass f;
    if (!f) f = (PFN_vkCreateRenderPass)vk_icdGetInstanceProcAddr(instance, "vkCreateRenderPass");
    return f(device, pCreateInfo, pAllocator, pRenderPass);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateSampler(VkDevice device, const VkSamplerCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSampler* pSampler) {
    static PFN_vkCreateSampler f;
    if (!f) f = (PFN_vkCreateSampler)vk_icdGetInstanceProcAddr(instance, "vkCreateSampler");
    return f(device, pCreateInfo, pAllocator, pSampler);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateSemaphore(VkDevice device, const VkSemaphoreCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSemaphore* pSemaphore) {
    static PFN_vkCreateSemaphore f;
    if (!f) f = (PFN_vkCreateSemaphore)vk_icdGetInstanceProcAddr(instance, "vkCreateSemaphore");
    return f(device, pCreateInfo, pAllocator, pSemaphore);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateShaderModule(VkDevice device, const VkShaderModuleCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkShaderModule* pShaderModule) {
    static PFN_vkCreateShaderModule f;
    if (!f) f = (PFN_vkCreateShaderModule)vk_icdGetInstanceProcAddr(instance, "vkCreateShaderModule");
    return f(device, pCreateInfo, pAllocator, pShaderModule);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateSwapchainKHR(VkDevice device, const VkSwapchainCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSwapchainKHR* pSwapchain) {
    static PFN_vkCreateSwapchainKHR f;
    if (!f) f = (PFN_vkCreateSwapchainKHR)vk_icdGetInstanceProcAddr(instance, "vkCreateSwapchainKHR");
    return f(device, pCreateInfo, pAllocator, pSwapchain);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyBuffer(VkDevice device, VkBuffer buffer, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyBuffer f;
    if (!f) f = (PFN_vkDestroyBuffer)vk_icdGetInstanceProcAddr(instance, "vkDestroyBuffer");
    f(device, buffer, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyBufferView(VkDevice device, VkBufferView bufferView, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyBufferView f;
    if (!f) f = (PFN_vkDestroyBufferView)vk_icdGetInstanceProcAddr(instance, "vkDestroyBufferView");
    f(device, bufferView, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyCommandPool(VkDevice device, VkCommandPool commandPool, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyCommandPool f;
    if (!f) f = (PFN_vkDestroyCommandPool)vk_icdGetInstanceProcAddr(instance, "vkDestroyCommandPool");
    f(device, commandPool, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyDebugUtilsMessengerEXT(VkInstance instance, VkDebugUtilsMessengerEXT messenger, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyDebugUtilsMessengerEXT f;
    if (!f) f = (PFN_vkDestroyDebugUtilsMessengerEXT)vk_icdGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT");
    f(instance, messenger, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyDescriptorPool(VkDevice device, VkDescriptorPool descriptorPool, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyDescriptorPool f;
    if (!f) f = (PFN_vkDestroyDescriptorPool)vk_icdGetInstanceProcAddr(instance, "vkDestroyDescriptorPool");
    f(device, descriptorPool, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyDescriptorSetLayout(VkDevice device, VkDescriptorSetLayout descriptorSetLayout, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyDescriptorSetLayout f;
    if (!f) f = (PFN_vkDestroyDescriptorSetLayout)vk_icdGetInstanceProcAddr(instance, "vkDestroyDescriptorSetLayout");
    f(device, descriptorSetLayout, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyDescriptorUpdateTemplate(VkDevice device, VkDescriptorUpdateTemplate descriptorUpdateTemplate, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyDescriptorUpdateTemplate f;
    if (!f) f = (PFN_vkDestroyDescriptorUpdateTemplate)vk_icdGetInstanceProcAddr(instance, "vkDestroyDescriptorUpdateTemplate");
    f(device, descriptorUpdateTemplate, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyDevice(VkDevice device, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyDevice f;
    if (!f) f = (PFN_vkDestroyDevice)vk_icdGetInstanceProcAddr(instance, "vkDestroyDevice");
    f(device, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyFence(VkDevice device, VkFence fence, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyFence f;
    if (!f) f = (PFN_vkDestroyFence)vk_icdGetInstanceProcAddr(instance, "vkDestroyFence");
    f(device, fence, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyFramebuffer(VkDevice device, VkFramebuffer framebuffer, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyFramebuffer f;
    if (!f) f = (PFN_vkDestroyFramebuffer)vk_icdGetInstanceProcAddr(instance, "vkDestroyFramebuffer");
    f(device, framebuffer, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyImage(VkDevice device, VkImage image, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyImage f;
    if (!f) f = (PFN_vkDestroyImage)vk_icdGetInstanceProcAddr(instance, "vkDestroyImage");
    f(device, image, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyImageView(VkDevice device, VkImageView imageView, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyImageView f;
    if (!f) f = (PFN_vkDestroyImageView)vk_icdGetInstanceProcAddr(instance, "vkDestroyImageView");
    f(device, imageView, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyInstance(VkInstance instance, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyInstance f;
    if (!f) f = (PFN_vkDestroyInstance)vk_icdGetInstanceProcAddr(instance, "vkDestroyInstance");
    f(instance, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyPipeline(VkDevice device, VkPipeline pipeline, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyPipeline f;
    if (!f) f = (PFN_vkDestroyPipeline)vk_icdGetInstanceProcAddr(instance, "vkDestroyPipeline");
    f(device, pipeline, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyPipelineCache(VkDevice device, VkPipelineCache pipelineCache, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyPipelineCache f;
    if (!f) f = (PFN_vkDestroyPipelineCache)vk_icdGetInstanceProcAddr(instance, "vkDestroyPipelineCache");
    f(device, pipelineCache, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyPipelineLayout(VkDevice device, VkPipelineLayout pipelineLayout, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyPipelineLayout f;
    if (!f) f = (PFN_vkDestroyPipelineLayout)vk_icdGetInstanceProcAddr(instance, "vkDestroyPipelineLayout");
    f(device, pipelineLayout, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyQueryPool(VkDevice device, VkQueryPool queryPool, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyQueryPool f;
    if (!f) f = (PFN_vkDestroyQueryPool)vk_icdGetInstanceProcAddr(instance, "vkDestroyQueryPool");
    f(device, queryPool, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyRenderPass(VkDevice device, VkRenderPass renderPass, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyRenderPass f;
    if (!f) f = (PFN_vkDestroyRenderPass)vk_icdGetInstanceProcAddr(instance, "vkDestroyRenderPass");
    f(device, renderPass, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroySampler(VkDevice device, VkSampler sampler, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroySampler f;
    if (!f) f = (PFN_vkDestroySampler)vk_icdGetInstanceProcAddr(instance, "vkDestroySampler");
    f(device, sampler, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroySemaphore(VkDevice device, VkSemaphore semaphore, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroySemaphore f;
    if (!f) f = (PFN_vkDestroySemaphore)vk_icdGetInstanceProcAddr(instance, "vkDestroySemaphore");
    f(device, semaphore, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyShaderModule(VkDevice device, VkShaderModule shaderModule, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyShaderModule f;
    if (!f) f = (PFN_vkDestroyShaderModule)vk_icdGetInstanceProcAddr(instance, "vkDestroyShaderModule");
    f(device, shaderModule, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroySurfaceKHR(VkInstance instance, VkSurfaceKHR surface, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroySurfaceKHR f;
    if (!f) f = (PFN_vkDestroySurfaceKHR)vk_icdGetInstanceProcAddr(instance, "vkDestroySurfaceKHR");
    f(instance, surface, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroySwapchainKHR(VkDevice device, VkSwapchainKHR swapchain, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroySwapchainKHR f;
    if (!f) f = (PFN_vkDestroySwapchainKHR)vk_icdGetInstanceProcAddr(instance, "vkDestroySwapchainKHR");
    f(device, swapchain, pAllocator);
}

VKAPI_ATTR VkResult VKAPI_CALL vkDeviceWaitIdle(VkDevice device) {
    static PFN_vkDeviceWaitIdle f;
    if (!f) f = (PFN_vkDeviceWaitIdle)vk_icdGetInstanceProcAddr(instance, "vkDeviceWaitIdle");
    return f(device);
}

VKAPI_ATTR VkResult VKAPI_CALL vkEndCommandBuffer(VkCommandBuffer commandBuffer) {
    static PFN_vkEndCommandBuffer f;
    if (!f) f = (PFN_vkEndCommandBuffer)vk_icdGetInstanceProcAddr(instance, "vkEndCommandBuffer");
    return f(commandBuffer);
}

VKAPI_ATTR VkResult VKAPI_CALL vkEnumerateDeviceExtensionProperties(VkPhysicalDevice physicalDevice, const char* pLayerName, uint32_t* pPropertyCount, VkExtensionProperties* pProperties) {
    static PFN_vkEnumerateDeviceExtensionProperties f;
    if (!f) f = (PFN_vkEnumerateDeviceExtensionProperties)vk_icdGetInstanceProcAddr(instance, "vkEnumerateDeviceExtensionProperties");
    return f(physicalDevice, pLayerName, pPropertyCount, pProperties);
}

VKAPI_ATTR VkResult VKAPI_CALL vkEnumerateInstanceExtensionProperties(const char* pLayerName, uint32_t* pPropertyCount, VkExtensionProperties* pProperties) {
    static PFN_vkEnumerateInstanceExtensionProperties f;
    if (!f) f = (PFN_vkEnumerateInstanceExtensionProperties)vk_icdGetInstanceProcAddr(NULL, "vkEnumerateInstanceExtensionProperties");
    return f(pLayerName, pPropertyCount, pProperties);
}

VKAPI_ATTR VkResult VKAPI_CALL vkEnumerateInstanceLayerProperties(uint32_t* pPropertyCount, VkLayerProperties* pProperties) {
    static PFN_vkEnumerateInstanceLayerProperties f;
    if (!f) f = (PFN_vkEnumerateInstanceLayerProperties)vk_icdGetInstanceProcAddr(NULL, "vkEnumerateInstanceLayerProperties");
    return f(pPropertyCount, pProperties);
}

VKAPI_ATTR VkResult VKAPI_CALL vkEnumeratePhysicalDevices(VkInstance instance, uint32_t* pPhysicalDeviceCount, VkPhysicalDevice* pPhysicalDevices) {
    static PFN_vkEnumeratePhysicalDevices f;
    if (!f) f = (PFN_vkEnumeratePhysicalDevices)vk_icdGetInstanceProcAddr(instance, "vkEnumeratePhysicalDevices");
    return f(instance, pPhysicalDeviceCount, pPhysicalDevices);
}

VKAPI_ATTR VkResult VKAPI_CALL vkFlushMappedMemoryRanges(VkDevice device, uint32_t memoryRangeCount, const VkMappedMemoryRange* pMemoryRanges) {
    static PFN_vkFlushMappedMemoryRanges f;
    if (!f) f = (PFN_vkFlushMappedMemoryRanges)vk_icdGetInstanceProcAddr(instance, "vkFlushMappedMemoryRanges");
    return f(device, memoryRangeCount, pMemoryRanges);
}

VKAPI_ATTR void VKAPI_CALL vkFreeCommandBuffers(VkDevice device, VkCommandPool commandPool, uint32_t commandBufferCount, const VkCommandBuffer* pCommandBuffers) {
    static PFN_vkFreeCommandBuffers f;
    if (!f) f = (PFN_vkFreeCommandBuffers)vk_icdGetInstanceProcAddr(instance, "vkFreeCommandBuffers");
    f(device, commandPool, commandBufferCount, pCommandBuffers);
}

VKAPI_ATTR VkResult VKAPI_CALL vkFreeDescriptorSets(VkDevice device, VkDescriptorPool descriptorPool, uint32_t descriptorSetCount, const VkDescriptorSet* pDescriptorSets) {
    static PFN_vkFreeDescriptorSets f;
    if (!f) f = (PFN_vkFreeDescriptorSets)vk_icdGetInstanceProcAddr(instance, "vkFreeDescriptorSets");
    return f(device, descriptorPool, descriptorSetCount, pDescriptorSets);
}

VKAPI_ATTR void VKAPI_CALL vkFreeMemory(VkDevice device, VkDeviceMemory memory, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkFreeMemory f;
    if (!f) f = (PFN_vkFreeMemory)vk_icdGetInstanceProcAddr(instance, "vkFreeMemory");
    f(device, memory, pAllocator);
}

VKAPI_ATTR VkDeviceAddress VKAPI_CALL vkGetBufferDeviceAddress(VkDevice device, const VkBufferDeviceAddressInfo* pInfo) {
    static PFN_vkGetBufferDeviceAddress f;
    if (!f) f = (PFN_vkGetBufferDeviceAddress)vk_icdGetInstanceProcAddr(instance, "vkGetBufferDeviceAddress");
    return f(device, pInfo);
}

VKAPI_ATTR void VKAPI_CALL vkGetBufferMemoryRequirements(VkDevice device, VkBuffer buffer, VkMemoryRequirements* pMemoryRequirements) {
    static PFN_vkGetBufferMemoryRequirements f;
    if (!f) f = (PFN_vkGetBufferMemoryRequirements)vk_icdGetInstanceProcAddr(instance, "vkGetBufferMemoryRequirements");
    f(device, buffer, pMemoryRequirements);
}

VKAPI_ATTR void VKAPI_CALL vkGetBufferMemoryRequirements2(VkDevice device, const VkBufferMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    static PFN_vkGetBufferMemoryRequirements2 f;
    if (!f) f = (PFN_vkGetBufferMemoryRequirements2)vk_icdGetInstanceProcAddr(instance, "vkGetBufferMemoryRequirements2");
    f(device, pInfo, pMemoryRequirements);
}

VKAPI_ATTR void VKAPI_CALL vkGetBufferMemoryRequirements2KHR(VkDevice device, const VkBufferMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    static PFN_vkGetBufferMemoryRequirements2KHR f;
    if (!f) f = (PFN_vkGetBufferMemoryRequirements2KHR)vk_icdGetInstanceProcAddr(instance, "vkGetBufferMemoryRequirements2KHR");
    f(device, pInfo, pMemoryRequirements);
}

VKAPI_ATTR void VKAPI_CALL vkGetDeviceBufferMemoryRequirements(VkDevice device, const VkDeviceBufferMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    static PFN_vkGetDeviceBufferMemoryRequirements f;
    if (!f) f = (PFN_vkGetDeviceBufferMemoryRequirements)vk_icdGetInstanceProcAddr(instance, "vkGetDeviceBufferMemoryRequirements");
    f(device, pInfo, pMemoryRequirements);
}

VKAPI_ATTR void VKAPI_CALL vkGetDeviceBufferMemoryRequirementsKHR(VkDevice device, const VkDeviceBufferMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    static PFN_vkGetDeviceBufferMemoryRequirementsKHR f;
    if (!f) f = (PFN_vkGetDeviceBufferMemoryRequirementsKHR)vk_icdGetInstanceProcAddr(instance, "vkGetDeviceBufferMemoryRequirementsKHR");
    f(device, pInfo, pMemoryRequirements);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetDeviceFaultInfoEXT(VkDevice device, VkDeviceFaultCountsEXT* pFaultCounts, VkDeviceFaultInfoEXT* pFaultInfo) {
    static PFN_vkGetDeviceFaultInfoEXT f;
    if (!f) f = (PFN_vkGetDeviceFaultInfoEXT)vk_icdGetInstanceProcAddr(instance, "vkGetDeviceFaultInfoEXT");
    return f(device, pFaultCounts, pFaultInfo);
}

VKAPI_ATTR void VKAPI_CALL vkGetDeviceImageMemoryRequirements(VkDevice device, const VkDeviceImageMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    static PFN_vkGetDeviceImageMemoryRequirements f;
    if (!f) f = (PFN_vkGetDeviceImageMemoryRequirements)vk_icdGetInstanceProcAddr(instance, "vkGetDeviceImageMemoryRequirements");
    f(device, pInfo, pMemoryRequirements);
}

VKAPI_ATTR void VKAPI_CALL vkGetDeviceImageMemoryRequirementsKHR(VkDevice device, const VkDeviceImageMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    static PFN_vkGetDeviceImageMemoryRequirementsKHR f;
    if (!f) f = (PFN_vkGetDeviceImageMemoryRequirementsKHR)vk_icdGetInstanceProcAddr(instance, "vkGetDeviceImageMemoryRequirementsKHR");
    f(device, pInfo, pMemoryRequirements);
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetDeviceProcAddr(VkDevice device, const char* pName) {
    static PFN_vkGetDeviceProcAddr f;
    if (!f) f = (PFN_vkGetDeviceProcAddr)vk_icdGetInstanceProcAddr(instance, "vkGetDeviceProcAddr");
    return f(device, pName);
}

VKAPI_ATTR void VKAPI_CALL vkGetDeviceQueue(VkDevice device, uint32_t queueFamilyIndex, uint32_t queueIndex, VkQueue* pQueue) {
    static PFN_vkGetDeviceQueue f;
    if (!f) f = (PFN_vkGetDeviceQueue)vk_icdGetInstanceProcAddr(instance, "vkGetDeviceQueue");
    f(device, queueFamilyIndex, queueIndex, pQueue);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetFenceStatus(VkDevice device, VkFence fence) {
    static PFN_vkGetFenceStatus f;
    if (!f) f = (PFN_vkGetFenceStatus)vk_icdGetInstanceProcAddr(instance, "vkGetFenceStatus");
    return f(device, fence);
}

VKAPI_ATTR void VKAPI_CALL vkGetImageMemoryRequirements(VkDevice device, VkImage image, VkMemoryRequirements* pMemoryRequirements) {
    static PFN_vkGetImageMemoryRequirements f;
    if (!f) f = (PFN_vkGetImageMemoryRequirements)vk_icdGetInstanceProcAddr(instance, "vkGetImageMemoryRequirements");
    f(device, image, pMemoryRequirements);
}

VKAPI_ATTR void VKAPI_CALL vkGetImageMemoryRequirements2(VkDevice device, const VkImageMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    static PFN_vkGetImageMemoryRequirements2 f;
    if (!f) f = (PFN_vkGetImageMemoryRequirements2)vk_icdGetInstanceProcAddr(instance, "vkGetImageMemoryRequirements2");
    f(device, pInfo, pMemoryRequirements);
}

VKAPI_ATTR void VKAPI_CALL vkGetImageMemoryRequirements2KHR(VkDevice device, const VkImageMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    static PFN_vkGetImageMemoryRequirements2KHR f;
    if (!f) f = (PFN_vkGetImageMemoryRequirements2KHR)vk_icdGetInstanceProcAddr(instance, "vkGetImageMemoryRequirements2KHR");
    f(device, pInfo, pMemoryRequirements);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryHostPointerPropertiesEXT(VkDevice device, VkExternalMemoryHandleTypeFlagBits handleType, const void* pHostPointer, VkMemoryHostPointerPropertiesEXT* pMemoryHostPointerProperties) {
    static PFN_vkGetMemoryHostPointerPropertiesEXT f;
    if (!f) f = (PFN_vkGetMemoryHostPointerPropertiesEXT)vk_icdGetInstanceProcAddr(instance, "vkGetMemoryHostPointerPropertiesEXT");
    return f(device, handleType, pHostPointer, pMemoryHostPointerProperties);
}

VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceFeatures(VkPhysicalDevice physicalDevice, VkPhysicalDeviceFeatures* pFeatures) {
    static PFN_vkGetPhysicalDeviceFeatures f;
    if (!f) f = (PFN_vkGetPhysicalDeviceFeatures)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceFeatures");
    f(physicalDevice, pFeatures);
}

VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceFeatures2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceFeatures2* pFeatures) {
    static PFN_vkGetPhysicalDeviceFeatures2 f;
    if (!f) f = (PFN_vkGetPhysicalDeviceFeatures2)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceFeatures2");
    f(physicalDevice, pFeatures);
}

VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceFormatProperties(VkPhysicalDevice physicalDevice, VkFormat format, VkFormatProperties* pFormatProperties) {
    static PFN_vkGetPhysicalDeviceFormatProperties f;
    if (!f) f = (PFN_vkGetPhysicalDeviceFormatProperties)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceFormatProperties");
    f(physicalDevice, format, pFormatProperties);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceImageFormatProperties2(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceImageFormatInfo2* pImageFormatInfo, VkImageFormatProperties2* pImageFormatProperties) {
    static PFN_vkGetPhysicalDeviceImageFormatProperties2 f;
    if (!f) f = (PFN_vkGetPhysicalDeviceImageFormatProperties2)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceImageFormatProperties2");
    return f(physicalDevice, pImageFormatInfo, pImageFormatProperties);
}

VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceMemoryProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties* pMemoryProperties) {
    static PFN_vkGetPhysicalDeviceMemoryProperties f;
    if (!f) f = (PFN_vkGetPhysicalDeviceMemoryProperties)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceMemoryProperties");
    f(physicalDevice, pMemoryProperties);
}

VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceMemoryProperties2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties2* pMemoryProperties) {
    static PFN_vkGetPhysicalDeviceMemoryProperties2 f;
    if (!f) f = (PFN_vkGetPhysicalDeviceMemoryProperties2)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceMemoryProperties2");
    f(physicalDevice, pMemoryProperties);
}

VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceMemoryProperties2KHR(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties2* pMemoryProperties) {
    static PFN_vkGetPhysicalDeviceMemoryProperties2KHR f;
    if (!f) f = (PFN_vkGetPhysicalDeviceMemoryProperties2KHR)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceMemoryProperties2KHR");
    f(physicalDevice, pMemoryProperties);
}

VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties* pProperties) {
    static PFN_vkGetPhysicalDeviceProperties f;
    if (!f) f = (PFN_vkGetPhysicalDeviceProperties)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceProperties");
    f(physicalDevice, pProperties);
}

VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceProperties2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties2* pProperties) {
    static PFN_vkGetPhysicalDeviceProperties2 f;
    if (!f) f = (PFN_vkGetPhysicalDeviceProperties2)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceProperties2");
    f(physicalDevice, pProperties);
}

VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceProperties2KHR(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties2* pProperties) {
    static PFN_vkGetPhysicalDeviceProperties2KHR f;
    if (!f) f = (PFN_vkGetPhysicalDeviceProperties2KHR)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceProperties2KHR");
    f(physicalDevice, pProperties);
}

VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyProperties(VkPhysicalDevice physicalDevice, uint32_t* pQueueFamilyPropertyCount, VkQueueFamilyProperties* pQueueFamilyProperties) {
    static PFN_vkGetPhysicalDeviceQueueFamilyProperties f;
    if (!f) f = (PFN_vkGetPhysicalDeviceQueueFamilyProperties)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceQueueFamilyProperties");
    f(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceCapabilitiesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, VkSurfaceCapabilitiesKHR* pSurfaceCapabilities) {
    static PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR f;
    if (!f) f = (PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
    return f(physicalDevice, surface, pSurfaceCapabilities);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceFormatsKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pSurfaceFormatCount, VkSurfaceFormatKHR* pSurfaceFormats) {
    static PFN_vkGetPhysicalDeviceSurfaceFormatsKHR f;
    if (!f) f = (PFN_vkGetPhysicalDeviceSurfaceFormatsKHR)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceSurfaceFormatsKHR");
    return f(physicalDevice, surface, pSurfaceFormatCount, pSurfaceFormats);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfacePresentModesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pPresentModeCount, VkPresentModeKHR* pPresentModes) {
    static PFN_vkGetPhysicalDeviceSurfacePresentModesKHR f;
    if (!f) f = (PFN_vkGetPhysicalDeviceSurfacePresentModesKHR)vk_icdGetInstanceProcAddr(instance, "vkGetPhysicalDeviceSurfacePresentModesKHR");
    return f(physicalDevice, surface, pPresentModeCount, pPresentModes);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetPipelineCacheData(VkDevice device, VkPipelineCache pipelineCache, size_t* pDataSize, void* pData) {
    static PFN_vkGetPipelineCacheData f;
    if (!f) f = (PFN_vkGetPipelineCacheData)vk_icdGetInstanceProcAddr(instance, "vkGetPipelineCacheData");
    return f(device, pipelineCache, pDataSize, pData);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetQueryPoolResults(VkDevice device, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount, size_t dataSize, void* pData, VkDeviceSize stride, VkQueryResultFlags flags) {
    static PFN_vkGetQueryPoolResults f;
    if (!f) f = (PFN_vkGetQueryPoolResults)vk_icdGetInstanceProcAddr(instance, "vkGetQueryPoolResults");
    return f(device, queryPool, firstQuery, queryCount, dataSize, pData, stride, flags);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetSemaphoreCounterValue(VkDevice device, VkSemaphore semaphore, uint64_t* pValue) {
    static PFN_vkGetSemaphoreCounterValue f;
    if (!f) f = (PFN_vkGetSemaphoreCounterValue)vk_icdGetInstanceProcAddr(instance, "vkGetSemaphoreCounterValue");
    return f(device, semaphore, pValue);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetSwapchainImagesKHR(VkDevice device, VkSwapchainKHR swapchain, uint32_t* pSwapchainImageCount, VkImage* pSwapchainImages) {
    static PFN_vkGetSwapchainImagesKHR f;
    if (!f) f = (PFN_vkGetSwapchainImagesKHR)vk_icdGetInstanceProcAddr(instance, "vkGetSwapchainImagesKHR");
    return f(device, swapchain, pSwapchainImageCount, pSwapchainImages);
}

VKAPI_ATTR VkResult VKAPI_CALL vkInvalidateMappedMemoryRanges(VkDevice device, uint32_t memoryRangeCount, const VkMappedMemoryRange* pMemoryRanges) {
    static PFN_vkInvalidateMappedMemoryRanges f;
    if (!f) f = (PFN_vkInvalidateMappedMemoryRanges)vk_icdGetInstanceProcAddr(instance, "vkInvalidateMappedMemoryRanges");
    return f(device, memoryRangeCount, pMemoryRanges);
}

VKAPI_ATTR VkResult VKAPI_CALL vkMapMemory(VkDevice device, VkDeviceMemory memory, VkDeviceSize offset, VkDeviceSize size, VkMemoryMapFlags flags, void** ppData) {
    static PFN_vkMapMemory f;
    if (!f) f = (PFN_vkMapMemory)vk_icdGetInstanceProcAddr(instance, "vkMapMemory");
    return f(device, memory, offset, size, flags, ppData);
}

VKAPI_ATTR VkResult VKAPI_CALL vkQueuePresentKHR(VkQueue queue, const VkPresentInfoKHR* pPresentInfo) {
    static PFN_vkQueuePresentKHR f;
    if (!f) f = (PFN_vkQueuePresentKHR)vk_icdGetInstanceProcAddr(instance, "vkQueuePresentKHR");
    return f(queue, pPresentInfo);
}

VKAPI_ATTR VkResult VKAPI_CALL vkQueueSubmit(VkQueue queue, uint32_t submitCount, const VkSubmitInfo* pSubmits, VkFence fence) {
    static PFN_vkQueueSubmit f;
    if (!f) f = (PFN_vkQueueSubmit)vk_icdGetInstanceProcAddr(instance, "vkQueueSubmit");
    return f(queue, submitCount, pSubmits, fence);
}

VKAPI_ATTR VkResult VKAPI_CALL vkQueueSubmit2(VkQueue queue, uint32_t submitCount, const VkSubmitInfo2* pSubmits, VkFence fence) {
    static PFN_vkQueueSubmit2 f;
    if (!f) f = (PFN_vkQueueSubmit2)vk_icdGetInstanceProcAddr(instance, "vkQueueSubmit2");
    return f(queue, submitCount, pSubmits, fence);
}

VKAPI_ATTR VkResult VKAPI_CALL vkQueueWaitIdle(VkQueue queue) {
    static PFN_vkQueueWaitIdle f;
    if (!f) f = (PFN_vkQueueWaitIdle)vk_icdGetInstanceProcAddr(instance, "vkQueueWaitIdle");
    return f(queue);
}

VKAPI_ATTR VkResult VKAPI_CALL vkResetCommandBuffer(VkCommandBuffer commandBuffer, VkCommandBufferResetFlags flags) {
    static PFN_vkResetCommandBuffer f;
    if (!f) f = (PFN_vkResetCommandBuffer)vk_icdGetInstanceProcAddr(instance, "vkResetCommandBuffer");
    return f(commandBuffer, flags);
}

VKAPI_ATTR VkResult VKAPI_CALL vkResetCommandPool(VkDevice device, VkCommandPool commandPool, VkCommandPoolResetFlags flags) {
    static PFN_vkResetCommandPool f;
    if (!f) f = (PFN_vkResetCommandPool)vk_icdGetInstanceProcAddr(instance, "vkResetCommandPool");
    return f(device, commandPool, flags);
}

VKAPI_ATTR VkResult VKAPI_CALL vkResetDescriptorPool(VkDevice device, VkDescriptorPool descriptorPool, VkDescriptorPoolResetFlags flags) {
    static PFN_vkResetDescriptorPool f;
    if (!f) f = (PFN_vkResetDescriptorPool)vk_icdGetInstanceProcAddr(instance, "vkResetDescriptorPool");
    return f(device, descriptorPool, flags);
}

VKAPI_ATTR VkResult VKAPI_CALL vkResetFences(VkDevice device, uint32_t fenceCount, const VkFence* pFences) {
    static PFN_vkResetFences f;
    if (!f) f = (PFN_vkResetFences)vk_icdGetInstanceProcAddr(instance, "vkResetFences");
    return f(device, fenceCount, pFences);
}

VKAPI_ATTR void VKAPI_CALL vkResetQueryPool(VkDevice device, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount) {
    static PFN_vkResetQueryPool f;
    if (!f) f = (PFN_vkResetQueryPool)vk_icdGetInstanceProcAddr(instance, "vkResetQueryPool");
    f(device, queryPool, firstQuery, queryCount);
}

VKAPI_ATTR void VKAPI_CALL vkSetHdrMetadataEXT(VkDevice device, uint32_t swapchainCount, const VkSwapchainKHR* pSwapchains, const VkHdrMetadataEXT* pMetadata) {
    static PFN_vkSetHdrMetadataEXT f;
    if (!f) f = (PFN_vkSetHdrMetadataEXT)vk_icdGetInstanceProcAddr(instance, "vkSetHdrMetadataEXT");
    f(device, swapchainCount, pSwapchains, pMetadata);
}

VKAPI_ATTR VkResult VKAPI_CALL vkSignalSemaphore(VkDevice device, const VkSemaphoreSignalInfo* pSignalInfo) {
    static PFN_vkSignalSemaphore f;
    if (!f) f = (PFN_vkSignalSemaphore)vk_icdGetInstanceProcAddr(instance, "vkSignalSemaphore");
    return f(device, pSignalInfo);
}

VKAPI_ATTR void VKAPI_CALL vkUnmapMemory(VkDevice device, VkDeviceMemory memory) {
    static PFN_vkUnmapMemory f;
    if (!f) f = (PFN_vkUnmapMemory)vk_icdGetInstanceProcAddr(instance, "vkUnmapMemory");
    f(device, memory);
}

VKAPI_ATTR void VKAPI_CALL vkUpdateDescriptorSetWithTemplate(VkDevice device, VkDescriptorSet descriptorSet, VkDescriptorUpdateTemplate descriptorUpdateTemplate, const void* pData) {
    static PFN_vkUpdateDescriptorSetWithTemplate f;
    if (!f) f = (PFN_vkUpdateDescriptorSetWithTemplate)vk_icdGetInstanceProcAddr(instance, "vkUpdateDescriptorSetWithTemplate");
    f(device, descriptorSet, descriptorUpdateTemplate, pData);
}

VKAPI_ATTR void VKAPI_CALL vkUpdateDescriptorSets(VkDevice device, uint32_t descriptorWriteCount, const VkWriteDescriptorSet* pDescriptorWrites, uint32_t descriptorCopyCount, const VkCopyDescriptorSet* pDescriptorCopies) {
    static PFN_vkUpdateDescriptorSets f;
    if (!f) f = (PFN_vkUpdateDescriptorSets)vk_icdGetInstanceProcAddr(instance, "vkUpdateDescriptorSets");
    f(device, descriptorWriteCount, pDescriptorWrites, descriptorCopyCount, pDescriptorCopies);
}

VKAPI_ATTR VkResult VKAPI_CALL vkWaitForFences(VkDevice device, uint32_t fenceCount, const VkFence* pFences, VkBool32 waitAll, uint64_t timeout) {
    static PFN_vkWaitForFences f;
    if (!f) f = (PFN_vkWaitForFences)vk_icdGetInstanceProcAddr(instance, "vkWaitForFences");
    return f(device, fenceCount, pFences, waitAll, timeout);
}

VKAPI_ATTR VkResult VKAPI_CALL vkWaitSemaphores(VkDevice device, const VkSemaphoreWaitInfo* pWaitInfo, uint64_t timeout) {
    static PFN_vkWaitSemaphores f;
    if (!f) f = (PFN_vkWaitSemaphores)vk_icdGetInstanceProcAddr(instance, "vkWaitSemaphores");
    return f(device, pWaitInfo, timeout);
}
