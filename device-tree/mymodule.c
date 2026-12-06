
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/mod_devicetable.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static const struct of_device_id trivial_dt_ids[] = {
    { .compatible = "lavy,lavymodel" },
    { }
};
static int trivial_probe(struct platform_device *pdev)
{
    struct device_node *np = pdev->dev.of_node;
    u32 addr_cells;
    u32 size_cells;

    if (of_property_read_u32(np, "#address-cells", &addr_cells))
        return -EINVAL;

    if (of_property_read_u32(np, "#size-cells", &size_cells))
        return -EINVAL;

    printk(KERN_INFO "Probe called\n");

    printk(KERN_INFO "Address cells: %u\n", addr_cells);
    printk(KERN_INFO "Size cells: %u\n", size_cells);

    printk(KERN_INFO "Magic packet: %d\n",
           of_get_property(np, "magic-packet", NULL) != NULL);

    return 0;
}

static void trivial_remove(struct platform_device *pdev)
{
    struct device_node *np = pdev->dev.of_node;
    u32 addr_cells;
    u32 size_cells;

    if (of_property_read_u32(np, "#address-cells", &addr_cells))
        return;

    if (of_property_read_u32(np, "#size-cells", &size_cells))
        return;

    printk(KERN_INFO "Remove called\n");

    printk(KERN_INFO "Address cells: %u\n", addr_cells);
    printk(KERN_INFO "Size cells: %u\n", size_cells);

    printk(KERN_INFO "Magic packet: %d\n",
           of_get_property(np, "magic-packet", NULL) != NULL);
}

static struct platform_driver dt_driver = {
    .probe = trivial_probe,
    .remove = trivial_remove,
    .driver = {
        .name = "trivial",
        .of_match_table = of_match_ptr(trivial_dt_ids),
    },
};

MODULE_LICENSE("GPL");
module_platform_driver(dt_driver);
